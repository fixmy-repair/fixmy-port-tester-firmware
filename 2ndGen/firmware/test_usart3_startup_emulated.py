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
from unicorn import UC_HOOK_MEM_WRITE

HERE = Path(__file__).resolve().parent
BUS = 0x20013000
READ16 = 0x21000
WRITE16 = 0x21010
READ32 = 0x21020
WRITE32 = 0x21030
WRITE8 = 0x21040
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
        self.emulator.uc.mem_write(BUS, struct.pack("<IIIIII",
            READ16 | 1, WRITE16 | 1, READ32 | 1, WRITE32 | 1,
            WRITE8 | 1, 0))
        self.regs = {
            0x40048004: 0xffffffff, 0x40053bfc: 0xa500,
            0x40053c72: 0xffc1, 0x40053c76: 0xffc2,
            0xe000e400: 0x12345678,
            0xe000ed18: 0x87654321,
        }
        self.writes = []
        self.trace = []
        self.emulator.uc.hook_add(UC_HOOK_CODE, self._io)

    def _io(self, uc, address, size, user_data) -> None:
        if address not in (READ16, WRITE16, READ32, WRITE32, WRITE8):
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
            elif address == WRITE8:
                value &= 0xff
            self.writes.append((target, value))
            self.trace.append((target, 4 if address == WRITE32 else
                               2 if address == WRITE16 else 1, value))
            self.regs[target] = value
            if target == 0xe000e401:
                self.regs[0xe000e400] = (
                    (self.regs[0xe000e400] & ~0xff00) | (value << 8))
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
        self.assertEqual(self.regs[USART3 + 8], 0x5ff)
        self.assertEqual(self.regs[USART3 + 0x0c], 0x80008000)
        self.assertEqual(self.regs[USART3 + 0x10], 0)
        self.assertEqual(self.regs[0x40051060], 289)
        self.assertEqual(self.regs[0xe000e400], 0x12342078)
        self.assertEqual(self.regs[0xe000ed18], 0x87654321)
        self.assertNotIn(0xe000e100, self.regs)

    def test_fractional_clock_and_irq_activation(self) -> None:
        self.assertEqual(self.call("gen2_usart3_prepare", pclk=50_000_000), 1)
        self.assertEqual(self.regs[USART3 + 8], 0x5f5)
        self.assertEqual(self.regs[USART3 + 0x0c], 0xa0008000)
        self.call("gen2_usart3_enable_rx_irq")
        self.assertEqual(self.regs[0xe000e280], 2)
        self.assertEqual(self.regs[0xe000e100], 2)
        self.assertEqual(self.regs[USART3 + 0x0c], 0xa000802c)

    def test_stock_inferred_84mhz_pclk1(self) -> None:
        self.assertEqual(self.call("gen2_usart3_prepare", pclk=84_000_000), 1)
        self.assertEqual(self.regs[USART3 + 8], 0x9f3)
        self.assertEqual(self.regs[USART3 + 0x0c], 0xa0008000)

    def test_pin_setup_write_order_matches_stock(self) -> None:
        stock = ProbeEmulator()
        stock.uc.mem_map(0x40000000, 0x60000)
        stock.uc.mem_write(0x4005403c, b"\xff")
        stock.call(0xc700, max_instructions=100000)
        for address, value, width in (
                (0x1fff8004, 168_000_000, 4),
                (0x40051060, 0x1ff, 4),
                (0x40048004, 0xffffffff, 4),
                (0x40053bfc, 0xa500, 2),
                (0x40053c72, 0xffc1, 2),
                (0x40053c76, 0xffc2, 2)):
            stock.uc.mem_write(address, value.to_bytes(width, "little"))
        stock_writes = []
        stock_trace = []

        def capture(uc, access, address, width, value, user_data):
            if address == 0x40048004 or 0x40053bfc <= address <= 0x40053c76:
                stock_writes.append((address, value))
            if 0x40000000 <= address < 0x40060000 or \
                    0xe000e000 <= address < 0xe000f000:
                stock_trace.append((address, width, value))

        stock.uc.hook_add(UC_HOOK_MEM_WRITE, capture)
        stock.call(0x10158, max_instructions=300000)
        self.assertEqual(self.call("gen2_usart3_prepare", pclk=84_000_000), 1)
        self.assertEqual(self.writes[:9], stock_writes)
        self.assertEqual(self.regs[0x40053c72], 0xfee0)
        self.assertEqual(self.regs[0x40053c76], 0xfee1)
        self.call("gen2_usart3_enable_rx_irq")
        self.assertEqual(len(stock_trace), 66)
        self.assertEqual(self.trace, stock_trace)

    def test_stock_task0_uart_registers_at_three_clocks(self) -> None:
        # Execute the supplied stock image's clock and task-0 initializer,
        # then compare the hardware register state with the replacement.
        # The stock interrupt router accepts a slot only when its reset
        # value has the unused-source sentinel 0x1ff.
        stock = ProbeEmulator()
        stock.uc.mem_map(0x40000000, 0x60000)
        stock.uc.mem_write(0x4005403c, bytes((0xff,)))
        stock.call(0xc700, max_instructions=100000)
        for pclk in (48_000_000, 50_000_000, 84_000_000):
            with self.subTest(pclk=pclk):
                stock.uc.mem_write(0x1fff8004,
                                   struct.pack("<I", pclk * 2))
                stock.uc.mem_write(0x40051060,
                                   struct.pack("<I", 0x1ff))
                stock.call(0x10158, max_instructions=300000)
                self.regs = {0x40048004: 0xffffffff,
                             0x40053bfc: 0xa500,
                             0x40053c72: 0xffc1,
                             0x40053c76: 0xffc2,
                             0xe000e400: 0x12345678,
                             0xe000ed18: 0x87654321}
                self.assertEqual(self.call("gen2_usart3_prepare", pclk=pclk),
                                 1)
                self.call("gen2_usart3_enable_rx_irq")
                for offset in (8, 0x0c, 0x10, 0x14, 0x18):
                    address = USART3 + offset
                    expected = struct.unpack("<I",
                        stock.uc.mem_read(address, 4))[0]
                    self.assertEqual(self.regs.get(address, 0), expected,
                                     hex(address))
                self.assertEqual(self.regs[0x40051060], 289)

    def test_invalid_clock_does_not_touch_registers(self) -> None:
        self.assertEqual(self.call("gen2_usart3_prepare", pclk=4_000_000), 0)
        self.assertEqual(self.writes, [])


if __name__ == "__main__":
    unittest.main()
