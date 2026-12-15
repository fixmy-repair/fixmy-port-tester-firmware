"""Compare the reconstructed LCD command stream with stock for rotations 0-3."""

import shutil
import struct
import subprocess
import unittest
from pathlib import Path

from build_probe import BUILD, read_elf
from emulate_probe import (
    ProbeEmulator, UC_ARM_REG_LR, UC_ARM_REG_PC,
    UC_ARM_REG_R0, UC_ARM_REG_R1, UC_HOOK_CODE,
)

HERE = Path(__file__).resolve().parent
TARGET_BUS = 0x20013000
CALLBACKS = tuple(range(0x21000, 0x21070, 0x10))
STOCK_CALLBACKS = {
    0xBB1C: "spi", 0x9AB0: "gpio", 0xB678: "reset",
    0xB614: "set", 0x6E10: "delay", 0xA290: "command",
    0xA284: "data",
}
NAMES = ("spi", "gpio", "reset", "set", "delay", "command", "data")


class LcdInitTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        gcc = shutil.which("arm-none-eabi-gcc")
        if gcc is None:
            raise RuntimeError("GNU Arm Embedded Toolchain is required")
        BUILD.mkdir(exist_ok=True)
        elf = BUILD / "lcd-init.elf"
        subprocess.run([
            gcc, "-mcpu=cortex-m4", "-mthumb", "-Os", "-std=c11",
            "-Wall", "-Wextra", "-Werror", "-ffreestanding",
            "-fno-builtin", "-nostdlib", "-T", str(HERE / "scan_model.ld"),
            str(HERE / "lcd_init.c"), "-lgcc", "-o", str(elf),
        ], check=True)
        cls.base, cls.code, cls.symbols = read_elf(elf)

    def setUp(self) -> None:
        self.stock = ProbeEmulator()
        self.target = ProbeEmulator()
        self.target.uc.mem_write(self.base, self.code)
        self.target.uc.mem_write(TARGET_BUS, struct.pack(
            "<8I", *(address | 1 for address in CALLBACKS), 0))
        self.stock_trace = []
        self.target_trace = []
        self.fail_on = None
        self.stock.uc.hook_add(UC_HOOK_CODE, self._stock_io)
        self.target.uc.hook_add(UC_HOOK_CODE, self._target_io)

    def _record(self, uc, name: str, trace: list) -> None:
        if name in ("reset", "set"):
            trace.append((name, uc.reg_read(UC_ARM_REG_R0),
                          uc.reg_read(UC_ARM_REG_R1)))
        elif name in ("spi", "gpio"):
            trace.append((name,))
        else:
            trace.append((name, uc.reg_read(UC_ARM_REG_R0) & 0xffffffff))
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    def _stock_io(self, uc, address, size, user_data) -> None:
        name = STOCK_CALLBACKS.get(address)
        if name is not None:
            self._record(uc, name, self.stock_trace)

    def _target_io(self, uc, address, size, user_data) -> None:
        if address in CALLBACKS:
            name = NAMES[CALLBACKS.index(address)]
            self._record(uc, name, self.target_trace)
            if name in ("spi", "gpio", "command", "data"):
                uc.reg_write(UC_ARM_REG_R0,
                             0 if self.fail_on == (name, len(self.target_trace))
                             else 1)

    def test_stock_lcd_initialization_for_every_rotation(self) -> None:
        for rotation in range(4):
            with self.subTest(rotation=rotation):
                self.stock_trace.clear()
                self.target_trace.clear()
                self.stock.uc.mem_write(0x1FFF848C, bytes((rotation,)))
                self.stock.call(0x9B0C, max_instructions=300000)
                self.target.call(self.symbols["gen2_lcd_initialize"],
                                 r0=TARGET_BUS, r1=rotation,
                                 max_instructions=300000)
                self.assertEqual(self.target.uc.reg_read(UC_ARM_REG_R0), 1)
                self.assertEqual(self.target_trace, self.stock_trace)
                self.assertEqual(len(self.target_trace), 138)

    def test_failed_lcd_byte_stops_initialization(self) -> None:
        self.fail_on = ("data", 11)
        self.target.call(self.symbols["gen2_lcd_initialize"],
                         r0=TARGET_BUS, r1=0)
        self.assertEqual(self.target.uc.reg_read(UC_ARM_REG_R0), 0)
        self.assertEqual(len(self.target_trace), 11)


if __name__ == "__main__":
    unittest.main()
