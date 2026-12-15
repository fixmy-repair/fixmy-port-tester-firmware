"""Exercise stock task-3/task-4 cadence with mock ADC and GPIO registers."""

import shutil
import struct
import subprocess
import unittest
from pathlib import Path

from build_probe import BUILD, read_elf
from emulate_probe import (
    ProbeEmulator, UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0,
    UC_ARM_REG_R1, UC_HOOK_CODE,
)

HERE = Path(__file__).resolve().parent
ADC_BUS, GPIO_BUS, STATE = 0x20013000, 0x20013100, 0x20013200
ADC_CALLBACKS = tuple(range(0x21000, 0x21060, 0x10))
GPIO_CALLBACKS = (0x21060, 0x21070)
ADC = 0x40040000


class ScanSchedulerTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        gcc = shutil.which("arm-none-eabi-gcc")
        if gcc is None:
            raise RuntimeError("GNU Arm Embedded Toolchain is required")
        BUILD.mkdir(exist_ok=True)
        elf = BUILD / "scan-scheduler.elf"
        subprocess.run([
            gcc, "-mcpu=cortex-m4", "-mthumb", "-mfpu=fpv4-sp-d16",
            "-mfloat-abi=hard", "-Os", "-std=c11", "-Wall", "-Wextra",
            "-Werror", "-ffreestanding", "-fno-builtin", "-nostdlib",
            "-T", str(HERE / "scan_model.ld"),
            *(str(HERE / filename) for filename in (
                "scan_scheduler.c", "scan_adc.c", "scan_gpio.c",
                "scan_model.c")), "-lgcc", "-o", str(elf),
        ], check=True)
        cls.base, cls.code, cls.symbols = read_elf(elf)

    def setUp(self) -> None:
        self.emu = ProbeEmulator()
        self.emu.uc.mem_write(self.base, self.code)
        self.emu.uc.mem_write(ADC_BUS, struct.pack(
            "<7I", *(address | 1 for address in ADC_CALLBACKS), 0))
        self.emu.uc.mem_write(GPIO_BUS, struct.pack(
            "<3I", *(address | 1 for address in GPIO_CALLBACKS), 0))
        self.emu.uc.mem_write(STATE, bytes(144))
        self.emu.uc.hook_add(UC_HOOK_CODE, self._io)
        self.regs = {0x4004800c: 0xffffffff, ADC + 0x0c: 0xfc,
                     ADC + 0x46: 1, ADC + 0x5c: 1000}
        self.events = []
        self.adc_stall = False

    def _io(self, uc, address, size, user_data) -> None:
        if address not in ADC_CALLBACKS + GPIO_CALLBACKS:
            return
        target = uc.reg_read(UC_ARM_REG_R0)
        if address in ADC_CALLBACKS:
            index = ADC_CALLBACKS.index(address)
            width = (8, 8, 16, 16, 32, 32)[index]
        else:
            index = GPIO_CALLBACKS.index(address)
            width = 16
        mask = (1 << width) - 1
        if index % 2 == 0:
            uc.reg_write(UC_ARM_REG_R0, self.regs.get(target, 0) & mask)
        else:
            value = uc.reg_read(UC_ARM_REG_R1) & mask
            self.regs[target] = value
            if target == ADC and value == 1:
                if not self.adc_stall:
                    self.regs[ADC + 0x46] = 1
                self.events.append("adc_start")
            elif target >= 0x40053800 and target <= 0x4005382a:
                self.events.append("selector")
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    def call(self, name: str, tick: int) -> int:
        self.emu.call(self.symbols[name], r0=STATE, r1=ADC_BUS,
                      r2=GPIO_BUS, r3=tick, stack_args=(10,))
        value = self.emu.uc.reg_read(UC_ARM_REG_R0)
        return value if value < 0x80000000 else value - 0x100000000

    def test_adc_precedes_selector_and_previous_contact_is_stored(self) -> None:
        self.assertEqual(self.call("scan_scheduler_prepare", 0), 1)
        self.assertEqual(self.call("scan_scheduler_poll", 9), 0)
        for tick in (10, 20, 30, 40):
            self.assertEqual(self.call("scan_scheduler_poll", tick), 1)
        self.assertEqual(self.call("scan_scheduler_poll", 49), 0)
        self.events.clear()
        self.regs[ADC + 0x5c] = 2000
        self.assertEqual(self.call("scan_scheduler_poll", 50), 3)
        self.assertEqual(self.emu.uc.mem_read(STATE + 8, 1)[0], 1)
        self.assertEqual(self.events[0], "adc_start")
        self.assertIn("selector", self.events)
        self.assertAlmostEqual(struct.unpack("<f", self.emu.uc.mem_read(
            STATE + 36 + 10 * 4, 4))[0], 3.3, places=5)
        self.events.clear()
        self.regs[ADC + 0x5c] = 3000
        self.assertEqual(self.call("scan_scheduler_poll", 100), 3)
        latest = struct.unpack("<f", self.emu.uc.mem_read(
            STATE + 36 + 10 * 4, 4))[0]
        self.assertAlmostEqual(latest, 3000 * 3.305 / 4096, places=5)
        self.assertEqual(self.emu.uc.mem_read(STATE + 8, 1)[0], 2)
        self.assertEqual(self.events[0], "adc_start")
        self.assertIn("selector", self.events)

    def test_adc_timeout_does_not_advance_contact(self) -> None:
        self.assertEqual(self.call("scan_scheduler_prepare", 0), 1)
        self.adc_stall = True
        self.regs[ADC + 0x46] = 0
        self.events.clear()
        self.assertEqual(self.call("scan_scheduler_poll", 50), -1)
        self.assertEqual(self.emu.uc.mem_read(STATE + 8, 1)[0], 0)
        self.assertNotIn("selector", self.events)
        self.adc_stall = False
        self.assertEqual(self.call("scan_scheduler_poll", 50), 3)
        self.assertEqual(self.emu.uc.mem_read(STATE + 8, 1)[0], 1)

    def test_lightning_channel_uses_the_same_stock_scan_tick(self) -> None:
        self.assertEqual(self.call("scan_scheduler_prepare", 0), 1)
        for position, expected_slot in ((13, 5), (18, 0), (19, 6)):
            self.emu.uc.mem_write(STATE + 8, bytes((position,)))
            self.emu.uc.mem_write(STATE, struct.pack("<I", 0))
            self.emu.uc.mem_write(STATE + 4, struct.pack("<I", 0))
            self.regs[ADC + 0x5e] = 1000 + position * 100
            self.assertEqual(self.call("scan_scheduler_poll", 50), 3)
            value = struct.unpack("<f", self.emu.uc.mem_read(
                STATE + 116 + expected_slot * 4, 4))[0]
            self.assertAlmostEqual(value, (1000 + position * 100) *
                                   3.305 / 4096, places=5)


if __name__ == "__main__":
    unittest.main()
