"""Compare stock and standalone second-generation clock register states."""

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
from unicorn import UC_HOOK_MEM_WRITE

HERE = Path(__file__).resolve().parent
BUS = 0x20013000
CALLBACKS = tuple(range(0x21000, 0x21060, 0x10))
REGISTERS = ((0x40048000, 4), (0x40048004, 4),
             (0x40048008, 4), (0x4004800c, 4),
             (0x40048010, 4), (0x400543fe, 2),
             (0x40054020, 4), (0x40054410, 1),
             (0x40054032, 1), (0x40054100, 4),
             (0x40010400, 4), (0x40010408, 4),
             (0x4005402a, 1), (0x40054026, 1))


class ClockTreeTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        gcc = shutil.which("arm-none-eabi-gcc")
        if gcc is None:
            raise RuntimeError("GNU Arm Embedded Toolchain is required")
        BUILD.mkdir(exist_ok=True)
        elf = BUILD / "clock-tree.elf"
        subprocess.run([
            gcc, "-mcpu=cortex-m4", "-mthumb", "-Os", "-std=c11",
            "-Wall", "-Wextra", "-Werror", "-ffreestanding",
            "-fno-builtin", "-nostdlib", "-T", str(HERE / "scan_model.ld"),
            str(HERE / "clock_tree.c"), "-lgcc", "-o", str(elf),
        ], check=True)
        cls.base, cls.code, cls.symbols = read_elf(elf)

    def setUp(self) -> None:
        self.stock = ProbeEmulator()
        self.stock.uc.mem_map(0x40000000, 0x60000)
        self.stock.uc.mem_write(0x4005403c,
                                struct.pack("<I", 0x28))
        self.target = ProbeEmulator()
        self.target.uc.mem_write(self.base, self.code)
        self.target.uc.mem_write(BUS, struct.pack(
            "<7I", *(address | 1 for address in CALLBACKS), 0))
        self.target.uc.hook_add(UC_HOOK_CODE, self._io)
        self.regs = {0x4005403c: 0x28}
        self.target_writes = []
        self.stock_writes = []

        def capture_stock(uc, access, address, width, value, user_data):
            if 0x40000000 <= address < 0x60000000:
                self.stock_writes.append((address, width, value))

        self.stock.uc.hook_add(UC_HOOK_MEM_WRITE, capture_stock)

    def _io(self, uc, address, size, user_data) -> None:
        if address not in CALLBACKS:
            return
        index = CALLBACKS.index(address)
        target = uc.reg_read(UC_ARM_REG_R0)
        width = (8, 8, 16, 16, 32, 32)[index]
        mask = (1 << width) - 1
        if index % 2 == 0:
            uc.reg_write(UC_ARM_REG_R0, self.regs.get(target, 0) & mask)
        else:
            value = uc.reg_read(UC_ARM_REG_R1) & mask
            self.regs[target] = value
            self.target_writes.append((target, width // 8, value))
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    def call(self, limit: int = 10) -> int:
        self.target.call(self.symbols["gen2_clock_prepare"],
                         r0=BUS, r1=limit)
        return self.target.uc.reg_read(UC_ARM_REG_R0)

    def test_stock_clock_register_end_state(self) -> None:
        self.stock.call(0xc700, max_instructions=100000)
        self.assertEqual(self.call(), 1)
        self.assertEqual(len(self.stock_writes), 46)
        self.assertEqual(self.target_writes, self.stock_writes)
        for address, width in REGISTERS:
            with self.subTest(address=hex(address)):
                reference = int.from_bytes(self.stock.uc.mem_read(
                    address, width), "little")
                self.assertEqual(self.regs.get(address, 0), reference)
        self.assertEqual(self.regs[0x40054020], 0x00112210)
        self.assertEqual(self.regs[0x40054100], 0x11102900)
        self.assertEqual(self.regs[0x40054026], 5)

    def test_unlocked_pll_never_becomes_system_source(self) -> None:
        self.regs[0x4005403c] = 0x08  # XTAL ready; PLL not ready.
        self.assertEqual(self.call(limit=4), 0)
        self.assertEqual(self.regs.get(0x40054026, 0) & 7, 0)
        self.assertEqual(self.regs.get(0x400543fe, 0), 0xa500)

    def test_pll_status_is_bit_five_not_bit_six(self) -> None:
        for flags, expected in ((0x20, 1), (0x40, 0)):
            with self.subTest(flags=hex(flags)):
                self.stock.uc.mem_write(0x4005403c, bytes((flags,)))
                self.stock.call(0x6018, r0=2)
                self.assertEqual(self.stock.uc.reg_read(UC_ARM_REG_R0),
                                 expected)
        self.regs[0x4005403c] = 0x48  # XTAL and source 3, no PLL.
        self.assertEqual(self.call(limit=4), 0)

    def test_oscillator_timeout_does_not_block_pll(self) -> None:
        # The stock XTAL helper returns after 0x1000 unsuccessful polls.
        # Source 2 can then still report PLL ready.
        self.stock.uc.mem_write(0x4005403c, b"\x20")
        self.regs[0x4005403c] = 0x20
        self.stock.call(0xc700, max_instructions=300000)
        self.assertEqual(self.call(limit=4), 1)
        self.assertEqual(self.target_writes, self.stock_writes)
        self.assertEqual(self.regs[0x40054026] & 7, 5)

    def test_preserves_unrelated_startup_register_bits(self) -> None:
        seeded = {0x40048000: 0x12345678,
                  0x40048004: 0x09080706,
                  0x40048008: 0xa5a5a5a5,
                  0x4004800c: 0xffffffff,
                  0x40054410: 0x0f,
                  0x40054100: 0x60,
                  0x40010408: 0xa5}
        for address, value in seeded.items():
            width = 1 if address == 0x40054410 else 4
            self.stock.uc.mem_write(address, value.to_bytes(width, "little"))
            self.regs[address] = value
        self.stock.call(0xc700, max_instructions=100000)
        self.assertEqual(self.call(), 1)
        self.assertEqual(self.target_writes, self.stock_writes)
        for address, width in REGISTERS:
            with self.subTest(address=hex(address)):
                reference = int.from_bytes(self.stock.uc.mem_read(
                    address, width), "little")
                self.assertEqual(self.regs.get(address, 0), reference)


if __name__ == "__main__":
    unittest.main()
