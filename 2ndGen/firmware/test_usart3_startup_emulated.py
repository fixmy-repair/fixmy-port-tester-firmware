"""Check stock-derived USART3 startup writes in Cortex-M4 Thumb emulation."""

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
BUS = 0x20013000
READ16 = 0x21000
WRITE16 = 0x21010
READ32 = 0x21020
WRITE32 = 0x21030
USART3 = 0x40021000


class UsartStartupTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        gcc = shutil.which("arm-none-eabi-gcc")
        if gcc is None:
            raise RuntimeError("GNU Arm Embedded Toolchain is required")
        BUILD.mkdir(exist_ok=True)
        elf = BUILD / "usart3-startup.elf"
        subprocess.run([
            gcc, "-mcpu=cortex-m4", "-mthumb", "-Os", "-std=c11",
            "-Wall", "-Wextra", "-Werror", "-ffreestanding", "-fno-builtin",
            "-nostdlib", "-T", str(HERE / "scan_model.ld"),
            str(HERE / "usart3_startup.c"), "-lgcc", "-o", str(elf),
        ], check=True)
        cls.base, cls.code, cls.symbols = read_elf(elf)

    def setUp(self) -> None:
        self.emulator = ProbeEmulator()
        self.emulator.uc.mem_write(self.base, self.code)
        self.emulator.uc.mem_write(BUS, struct.pack("<IIIII",
            READ16 | 1, WRITE16 | 1, READ32 | 1, WRITE32 | 1, 0))
        self.regs = {
            0x40048004: 0xffffffff, 0x40053bfc: 0xa500,
            0x40053c72: 0xffc1, 0x40053c76: 0xffc2,
            0xe000e400: 0x12345678,
            0xe000ed18: 0x87654321,
        }
        self.writes = []
        self.emulator.uc.hook_add(UC_HOOK_CODE, self._io)

    def _io(self, uc, address, size, user_data) -> None:
        if address not in (READ16, WRITE16, READ32, WRITE32):
            return
        target = uc.reg_read(UC_ARM_REG_R0)
        if address in (READ16, READ32):
            value = self.regs.get(target, 0)
            uc.reg_write(UC_ARM_REG_R0,
                         value & (0xffff if address == READ16 else 0xffffffff))
        else:
            value = uc.reg_read(UC_ARM_REG_R1)
            if address == WRITE16:
                value &= 0xffff
            self.writes.append((target, value))
            self.regs[target] = value
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    def call(self, name: str, *, pclk: int = 0) -> int:
        self.emulator.call(self.symbols[name], r0=BUS, r1=pclk)
        return self.emulator.uc.reg_read(UC_ARM_REG_R0)

    def test_exact_48mhz_clock_and_pin_setup(self) -> None:
        self.assertEqual(self.call("gen2_usart3_prepare", pclk=48_000_000), 1)
        self.assertEqual(self.regs[0x40048004] & 0x04000000, 0)
        self.assertEqual(self.regs[0x40053c72] & 0x3f, 0x20)
        self.assertEqual(self.regs[0x40053c76] & 0x3f, 0x21)
        self.assertEqual(self.regs[0x40053bfc], 0xa500)
        self.assertEqual(self.regs[USART3 + 8], 0x57f)
        self.assertEqual(self.regs[USART3 + 0x10], 0x8000800c)
        self.assertEqual(self.regs[0x40051060], 289)
        self.assertEqual(self.regs[0xe000e400], 0x12342078)
        self.assertEqual(self.regs[0xe000ed18], 0x87654321)
        self.assertNotIn(0xe000e100, self.regs)

    def test_fractional_clock_and_irq_activation(self) -> None:
        self.assertEqual(self.call("gen2_usart3_prepare", pclk=50_000_000), 1)
        self.assertEqual(self.regs[USART3 + 8], 0x576)
        self.assertEqual(self.regs[USART3 + 0x10], 0xa000800c)
        self.call("gen2_usart3_enable_rx_irq")
        self.assertEqual(self.regs[0xe000e280], 2)
        self.assertEqual(self.regs[0xe000e100], 2)
        self.assertEqual(self.regs[USART3 + 0x10], 0xa000802c)

    def test_stock_inferred_84mhz_pclk1(self) -> None:
        self.assertEqual(self.call("gen2_usart3_prepare", pclk=84_000_000), 1)
        self.assertEqual(self.regs[USART3 + 8], 0x974)
        self.assertEqual(self.regs[USART3 + 0x10], 0xa000800c)

    def test_invalid_clock_does_not_touch_registers(self) -> None:
        self.assertEqual(self.call("gen2_usart3_prepare", pclk=4_000_000), 0)
        self.assertEqual(self.writes, [])


if __name__ == "__main__":
    unittest.main()
