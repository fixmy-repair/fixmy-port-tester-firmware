"""Compare ADC1 counts and scaling with the stock measurement service."""

import shutil
import struct
import subprocess
import unittest
from pathlib import Path

from build_probe import BUILD, read_elf
from emulate_probe import (
    ProbeEmulator, ADC_RECORD, UC_ARM_REG_LR, UC_ARM_REG_PC,
    UC_ARM_REG_R0, UC_ARM_REG_R1, UC_HOOK_CODE,
)

HERE = Path(__file__).resolve().parent
BUS = 0x20013000
OUT = 0x20013100
CALLBACKS = (0x21000, 0x21010, 0x21020,
             0x21030, 0x21040, 0x21050)
ADC = 0x40040000


class ScanAdcTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        gcc = shutil.which("arm-none-eabi-gcc")
        if gcc is None:
            raise RuntimeError("GNU Arm Embedded Toolchain is required")
        BUILD.mkdir(exist_ok=True)
        elf = BUILD / "scan-adc.elf"
        subprocess.run([
            gcc, "-mcpu=cortex-m4", "-mthumb", "-mfpu=fpv4-sp-d16",
            "-mfloat-abi=hard", "-Os", "-std=c11", "-Wall", "-Wextra",
            "-Werror", "-ffreestanding", "-fno-builtin", "-nostdlib",
            "-T", str(HERE / "scan_model.ld"),
            str(HERE / "scan_adc.c"), str(HERE / "scan_model.c"),
            "-lgcc", "-o", str(elf),
        ], check=True)
        cls.base, cls.code, cls.symbols = read_elf(elf)

    def setUp(self) -> None:
        self.target = ProbeEmulator()
        self.target.uc.mem_write(self.base, self.code)
        self.target.uc.mem_write(BUS, struct.pack("<7I",
            *(address | 1 for address in CALLBACKS), 0))
        self.target.uc.hook_add(UC_HOOK_CODE, self._io)
        self.regs = {0x4004800c: 0xffffffff, ADC + 0x0c: 0xfc,
                     ADC + 0x46: 1}
        self.writes = []

    def _io(self, uc, address, size, user_data) -> None:
        if address not in CALLBACKS:
            return
        target = uc.reg_read(UC_ARM_REG_R0)
        width = (8, 8, 16, 16, 32, 32)[CALLBACKS.index(address)]
        mask = (1 << width) - 1
        if CALLBACKS.index(address) % 2 == 0:
            uc.reg_write(UC_ARM_REG_R0, self.regs.get(target, 0) & mask)
        else:
            value = uc.reg_read(UC_ARM_REG_R1) & mask
            self.regs[target] = value
            self.writes.append((target, value))
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    def call(self, name: str, *, r1: int = 0, r2: int = 0) -> int:
        self.target.call(self.symbols[name], r0=BUS, r1=r1, r2=r2)
        return self.target.uc.reg_read(UC_ARM_REG_R0)

    def test_prepare_stock_channel_sequence(self) -> None:
        self.regs[ADC + 2] = 0xffff
        self.regs[ADC + 4] = 0xffff
        self.assertEqual(self.call("scan_adc_prepare"), 1)
        self.assertEqual(self.regs[0x4004800c] & 1, 0)
        self.assertEqual(self.regs[ADC], 0)
        self.assertEqual(self.regs[ADC + 2], 0xff0c)
        self.assertEqual(self.regs[ADC + 4], 0xfffb)
        self.assertEqual(self.regs[ADC + 0x47], 0)
        self.assertEqual([self.regs[ADC + 0x20 + channel]
                          for channel in range(2, 8)], [2] * 6)
        self.assertEqual(self.regs[ADC + 0x0c] & 0xfc, 0xfc)

    def test_six_counts_match_stock_voltage_buffer(self) -> None:
        counts = (0, 200, 1024, 2048, 3072, 4095)
        for index, count in enumerate(counts):
            self.regs[ADC + 0x50 + 2 * (index + 2)] = count
        self.target.uc.mem_write(OUT, bytes(24))
        self.assertEqual(self.call("scan_adc_sample", r1=10, r2=OUT), 1)
        actual = struct.unpack("<6f", self.target.uc.mem_read(OUT, 24))
        stock = ProbeEmulator()
        stock.adc_counts = counts
        stock.call(0x5fb8)
        expected = struct.unpack("<6f", stock.uc.mem_read(ADC_RECORD, 24))
        for observed, reference in zip(actual, expected):
            self.assertAlmostEqual(observed, reference, places=6)
        self.assertEqual(self.regs[ADC + 0x46] & 1, 0)
        self.assertEqual(self.regs[ADC], 1)

    def test_timeout_preserves_previous_results(self) -> None:
        self.regs[ADC + 0x46] = 0
        prior = struct.pack("<6f", *(0.5 * i for i in range(6)))
        self.target.uc.mem_write(OUT, prior)
        self.assertEqual(self.call("scan_adc_sample", r1=4, r2=OUT), 0)
        self.assertEqual(bytes(self.target.uc.mem_read(OUT, 24)), prior)


if __name__ == "__main__":
    unittest.main()
