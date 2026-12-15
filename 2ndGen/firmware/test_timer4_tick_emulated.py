"""Compare standalone TIMER4 initialization and tick IRQ with stock code."""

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
BUS, TICK = 0x20013000, 0x20013100
GPIO_BUS, KEYS = 0x20013200, 0x20013300
CALLBACKS = tuple(range(0x21000, 0x21070, 0x10))
REGISTERS = ((0x40048008, 4), (0x40017042, 2),
             (0x40017046, 2), (0x40017048, 2), (0x4001704a, 2),
             (0x4005105c, 4), (0xe000e400, 1),
             (0xe000e280, 4), (0xe000e100, 4))


class Timer4TickTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        gcc = shutil.which("arm-none-eabi-gcc")
        if gcc is None:
            raise RuntimeError("GNU Arm Embedded Toolchain is required")
        BUILD.mkdir(exist_ok=True)
        elf = BUILD / "timer4-tick.elf"
        subprocess.run([
            gcc, "-mcpu=cortex-m4", "-mthumb", "-Os", "-std=c11",
            "-Wall", "-Wextra", "-Werror", "-ffreestanding",
            "-fno-builtin", "-nostdlib", "-T", str(HERE / "scan_model.ld"),
            str(HERE / "timer4_tick.c"), str(HERE / "keys.c"),
            "-lgcc", "-o", str(elf),
        ], check=True)
        cls.base, cls.code, cls.symbols = read_elf(elf)

    def setUp(self) -> None:
        self.stock = ProbeEmulator()
        self.stock.uc.mem_map(0x40000000, 0x60000)
        self.stock.uc.mem_write(0x40048008, struct.pack("<I", 0xffffffff))
        self.stock.uc.mem_write(0x4005105c, struct.pack("<I", 0x1ff))
        self.target = ProbeEmulator()
        self.target.uc.mem_write(self.base, self.code)
        self.target.uc.mem_write(BUS, struct.pack(
            "<6I", *(address | 1 for address in CALLBACKS[:5]), 0))
        self.target.uc.mem_write(GPIO_BUS, struct.pack(
            "<3I", CALLBACKS[5] | 1, CALLBACKS[6] | 1, 0))
        self.target.uc.hook_add(UC_HOOK_CODE, self._io)
        self.regs = {0x40048008: 0xffffffff, 0x4005105c: 0x1ff}

    def _io(self, uc, address, size, user_data) -> None:
        if address not in CALLBACKS:
            return
        index = CALLBACKS.index(address)
        target = uc.reg_read(UC_ARM_REG_R0)
        width = (16, 8, 16, 32, 32, 16, 16)[index]
        mask = (1 << width) - 1
        if index in (0, 3, 5):
            uc.reg_write(UC_ARM_REG_R0, self.regs.get(target, 0) & mask)
        else:
            value = uc.reg_read(UC_ARM_REG_R1) & mask
            self.regs[target] = value
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    def call(self, name: str, r1: int = 0) -> int:
        self.target.call(self.symbols[name], r0=BUS, r1=r1)
        return self.target.uc.reg_read(UC_ARM_REG_R0)

    def test_stock_timer_setup_registers(self) -> None:
        self.stock.call(0x10044)
        self.assertEqual(self.call("timer4_tick_prepare"), 1)
        for address, width in REGISTERS:
            with self.subTest(address=hex(address)):
                reference = int.from_bytes(self.stock.uc.mem_read(
                    address, width), "little")
                self.assertEqual(self.regs.get(address, 0), reference)
        self.assertEqual(self.regs[0x40017042], 0x2904)
        self.assertEqual(self.regs[0x40017048], 0x113)
        self.assertEqual(self.regs[0x4005105c], 0x146)

    def test_stock_tick_irq_acknowledgement_and_counter(self) -> None:
        def skip_key_debounce(uc, address, size, user_data) -> None:
            if address == 0xedb0:
                uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

        self.stock.uc.hook_add(UC_HOOK_CODE, skip_key_debounce)
        self.stock.uc.mem_write(0x40017048, struct.pack("<H", 0x313))
        self.stock.uc.mem_write(0x1fff8008, struct.pack("<I", 7))
        self.stock.call(0x10130)
        self.regs[0x40017048] = 0x313
        self.target.uc.mem_write(TICK, struct.pack("<I", 7))
        self.assertEqual(self.call("timer4_tick_service", TICK), 1)
        self.assertEqual(self.regs[0x40017048], int.from_bytes(
            self.stock.uc.mem_read(0x40017048, 2), "little"))
        self.assertEqual(int.from_bytes(self.target.uc.mem_read(TICK, 4),
                                        "little"), int.from_bytes(
            self.stock.uc.mem_read(0x1fff8008, 4), "little"))

    def test_stock_full_irq_with_key_debounce(self) -> None:
        self.stock.call(0x59ee, r0=0x152c8, r1=0x1fff8000, r2=0x520)
        self.stock.uc.mem_write(0x1fff84ca, b"\x01")
        initial = bytes(self.stock.uc.mem_read(0x1fff84cc, 42))
        self.target.uc.mem_write(KEYS, initial)
        self.stock.uc.mem_write(0x40017048, struct.pack("<H", 0x313))
        self.regs[0x40017048] = 0x313
        self.stock.uc.mem_write(0x1fff8008, struct.pack("<I", 7))
        self.target.uc.mem_write(TICK, struct.pack("<I", 7))
        # PA0 pressed, PA1 and PB0 released.
        self.stock.uc.mem_write(0x40053800, struct.pack("<I", 2))
        self.stock.uc.mem_write(0x40053810, struct.pack("<I", 1))
        self.regs[0x40053800] = 2
        self.regs[0x40053810] = 1
        self.stock.call(0x10130)
        self.target.call(self.symbols["timer4_tick_service_keys"],
                         r0=BUS, r1=TICK, r2=GPIO_BUS, r3=KEYS)
        self.assertEqual(self.target.uc.reg_read(UC_ARM_REG_R0), 1)
        self.assertEqual(self.regs[0x40017048], int.from_bytes(
            self.stock.uc.mem_read(0x40017048, 2), "little"))
        self.assertEqual(self.target.uc.mem_read(KEYS, 42),
                         self.stock.uc.mem_read(0x1fff84cc, 42))
        self.assertEqual(self.target.uc.mem_read(TICK, 4),
                         self.stock.uc.mem_read(0x1fff8008, 4))


if __name__ == "__main__":
    unittest.main()
