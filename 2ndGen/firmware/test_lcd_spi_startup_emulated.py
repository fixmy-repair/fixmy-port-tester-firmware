"""Compare every SPI3 setup register write with stock USBFIX_V0.4.6."""

import random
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
READ16, WRITE16, READ32, WRITE32 = (0x21000, 0x21010, 0x21020, 0x21030)
REGISTERS = (
    0x40048004, 0x40053bfc, 0x40053c5a, 0x40053c5e,
    0x40020000, 0x40020004, 0x4002000c, 0x40020018,
    0x40048010, 0x40053000, 0x40053080, 0x40053084,
    0x40053088, 0x4005308c, 0x40053090, 0x40053094,
    0x40053098, 0x4005309c, 0x40010818,
)


class LcdSpiStartupTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        gcc = shutil.which("arm-none-eabi-gcc")
        if gcc is None:
            raise RuntimeError("GNU Arm Embedded Toolchain is required")
        BUILD.mkdir(exist_ok=True)
        elf = BUILD / "lcd-spi-startup.elf"
        subprocess.run([
            gcc, "-mcpu=cortex-m4", "-mthumb", "-Os", "-std=c11",
            "-Wall", "-Wextra", "-Werror", "-ffreestanding", "-fno-builtin",
            "-nostdlib", "-T", str(HERE / "scan_model.ld"),
            str(HERE / "lcd_spi_startup.c"), "-lgcc", "-o", str(elf),
        ], check=True)
        cls.base, cls.code, cls.symbols = read_elf(elf)

    def stock_trace(self, seeds: dict[int, int]) -> list[tuple[int, int, int]]:
        stock = ProbeEmulator()
        for base in (0x40010000, 0x40020000, 0x40048000, 0x40053000):
            stock.uc.mem_map(base, 0x1000)
        for address, value in seeds.items():
            width = 2 if address in (0x40053c5a, 0x40053c5e) else 4
            stock.uc.mem_write(address, value.to_bytes(4, "little")[:width])
        writes = []

        def capture(uc, access, address, width, value, user_data):
            if 0x40000000 <= address < 0x60000000:
                writes.append((address, width, value & ((1 << (8 * width)) - 1)))

        stock.uc.hook_add(UC_HOOK_MEM_WRITE, capture)
        stock.call(0xbb1c, max_instructions=200000)
        return writes

    def replacement_trace(self, seeds: dict[int, int]) -> list[tuple[int, int, int]]:
        replacement = ProbeEmulator()
        replacement.uc.mem_write(self.base, self.code)
        replacement.uc.mem_write(BUS, struct.pack(
            "<5I", READ16 | 1, WRITE16 | 1, READ32 | 1, WRITE32 | 1, 0))
        registers = dict(seeds)
        writes = []

        def io(uc, address, size, user_data):
            if address not in (READ16, WRITE16, READ32, WRITE32):
                return
            target = uc.reg_read(UC_ARM_REG_R0)
            width = 2 if address in (READ16, WRITE16) else 4
            mask = (1 << (8 * width)) - 1
            if address in (READ16, READ32):
                uc.reg_write(UC_ARM_REG_R0, registers.get(target, 0) & mask)
            else:
                value = uc.reg_read(UC_ARM_REG_R1) & mask
                writes.append((target, width, value))
                registers[target] = value
            uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

        replacement.uc.hook_add(UC_HOOK_CODE, io)
        replacement.call(self.symbols["gen2_lcd_spi_prepare"],
                         r0=BUS, max_instructions=200000)
        self.assertEqual(replacement.uc.reg_read(UC_ARM_REG_R0), 1)
        return writes

    def test_exact_stock_write_sequence(self) -> None:
        rng = random.Random(0x4051)
        seeds_list = [
            {address: 0 for address in REGISTERS},
            {address: 0xffffffff for address in REGISTERS},
            {address: rng.getrandbits(32) for address in REGISTERS},
        ]
        for seeds in seeds_list:
            with self.subTest(seed=seeds[0x40048004]):
                stock = self.stock_trace(seeds)
                replacement = self.replacement_trace(seeds)
                self.assertEqual(len(stock), 67)
                self.assertEqual(replacement, stock)

    def test_incomplete_bus_rejected_without_writes(self) -> None:
        replacement = ProbeEmulator()
        replacement.uc.mem_write(self.base, self.code)
        replacement.call(self.symbols["gen2_lcd_spi_prepare"], r0=0)
        self.assertEqual(replacement.uc.reg_read(UC_ARM_REG_R0), 0)


if __name__ == "__main__":
    unittest.main()
