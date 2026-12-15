"""Compare target GPIO writes with all 20 stock selector call sequences."""

import shutil
import struct
import subprocess
import unittest
from pathlib import Path

from build_probe import BUILD, read_elf
from emulate_probe import (
    ProbeEmulator, SCAN_POSITION, UC_ARM_REG_LR, UC_ARM_REG_PC,
    UC_ARM_REG_R0, UC_ARM_REG_R1, UC_HOOK_CODE,
)

HERE = Path(__file__).resolve().parent
BUS = 0x20013000
READ = 0x21000
WRITE = 0x21010
SET_BASE = 0x4005380a
RESET_BASE = 0x40053808
PINS = ((0, 0x100), (1, 0x8000), (1, 0x4000),
        (2, 0x2000), (2, 0x4000), (2, 0x8000))


class ScanGpioTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        gcc = shutil.which("arm-none-eabi-gcc")
        if gcc is None:
            raise RuntimeError("GNU Arm Embedded Toolchain is required")
        BUILD.mkdir(exist_ok=True)
        elf = BUILD / "scan-gpio.elf"
        subprocess.run([
            gcc, "-mcpu=cortex-m4", "-mthumb", "-Os", "-std=c11",
            "-Wall", "-Wextra", "-Werror", "-ffreestanding", "-fno-builtin",
            "-nostdlib", "-T", str(HERE / "scan_model.ld"),
            str(HERE / "scan_gpio.c"), str(HERE / "scan_model.c"),
            "-lgcc", "-o", str(elf),
        ], check=True)
        cls.base, cls.code, cls.symbols = read_elf(elf)

    def setUp(self) -> None:
        self.target = ProbeEmulator()
        self.target.uc.mem_write(self.base, self.code)
        self.target.uc.mem_write(BUS, struct.pack("<III", READ | 1,
                                                WRITE | 1, 0))
        self.target.uc.hook_add(UC_HOOK_CODE, self._io)
        self.stock = ProbeEmulator()
        self.regs = {}
        self.writes = []

    def _io(self, uc, address, size, user_data) -> None:
        if address not in (READ, WRITE):
            return
        target = uc.reg_read(UC_ARM_REG_R0)
        if address == READ:
            uc.reg_write(UC_ARM_REG_R0, self.regs.get(target, 0))
        else:
            value = uc.reg_read(UC_ARM_REG_R1) & 0xffff
            self.writes.append((target, value))
            self.regs[target] = value
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    def test_all_positions_match_stock_gpio_order(self) -> None:
        for position in range(1, 21):
            with self.subTest(position=position):
                self.regs.clear()
                self.writes.clear()
                self.target.call(self.symbols["scan_gpio_select"],
                                 r0=BUS, r1=position)
                self.assertEqual(self.target.uc.reg_read(UC_ARM_REG_R0), 1)
                self.stock.uc.mem_write(SCAN_POSITION,
                                        bytes((position - 1,)))
                events = self.stock.call(0x10b60)
                selectors = [(name, port, pin) for name, port, pin, _, _
                             in events if name in ("selector_s", "selector_r")]
                expected = []
                accumulated = {}
                for name, port, pin in selectors:
                    address = ((SET_BASE if name == "selector_s" else RESET_BASE)
                               + port * 0x10)
                    accumulated[address] = accumulated.get(address, 0) | pin
                    expected.append((address, accumulated[address]))
                self.assertEqual(self.writes, expected)

    def test_invalid_position_never_writes_gpio(self) -> None:
        for position in (0, 21, 255):
            self.target.call(self.symbols["scan_gpio_select"],
                             r0=BUS, r1=position)
            self.assertEqual(self.target.uc.reg_read(UC_ARM_REG_R0), 0)
        self.assertEqual(self.writes, [])

    def test_pin_configuration_matches_stock_task4(self) -> None:
        self.stock.uc.mem_map(0x40053000, 0x2000)
        self.target.call(self.symbols["scan_gpio_prepare"], r0=BUS)
        self.assertEqual(self.target.uc.reg_read(UC_ARM_REG_R0), 1)
        self.stock.call(0x10250)
        for port, position in ((2, 13), (2, 14), (2, 15),
                               (0, 8), (1, 15), (1, 14)):
            pcr = 0x40053c00 + port * 0x40 + position * 4
            for address in (pcr, pcr + 2):
                stock_value = struct.unpack("<H",
                    self.stock.uc.mem_read(address, 2))[0]
                self.assertEqual(self.regs[address], stock_value,
                                 f"GPIO register 0x{address:08x}")
        self.assertEqual(self.regs[0x40053bfc], 0xa500)
        self.assertEqual(self.writes[-3:], [
            (RESET_BASE, 0x100),
            (RESET_BASE + 0x10, 0x8000),
            (RESET_BASE + 0x10, 0xc000),
        ])


if __name__ == "__main__":
    unittest.main()
