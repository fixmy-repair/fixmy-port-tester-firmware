"""Compare the reconstructed battery filter and levels with stock code."""

import shutil
import struct
import subprocess
import unittest
from pathlib import Path

from build_probe import BUILD, read_elf
from emulate_probe import (
    ProbeEmulator, UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_S0,
    UC_HOOK_CODE,
)


HERE = Path(__file__).resolve().parent
STATE = 0x20013000


class BatteryTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        if shutil.which("arm-none-eabi-gcc") is None:
            raise RuntimeError("GNU Arm Embedded Toolchain is required")
        BUILD.mkdir(exist_ok=True)
        elf = BUILD / "battery.elf"
        subprocess.run([
            "arm-none-eabi-gcc", "-mcpu=cortex-m4", "-mthumb",
            "-mfpu=fpv4-sp-d16", "-mfloat-abi=hard", "-Os", "-std=c11",
            "-Wall", "-Wextra", "-Werror", "-ffreestanding",
            "-fno-builtin", "-nostdlib", "-T", str(HERE / "scan_model.ld"),
            str(HERE / "battery.c"), "-lgcc", "-o", str(elf),
        ], check=True)
        cls.base, cls.code, cls.symbols = read_elf(elf)

    def setUp(self) -> None:
        self.stock = ProbeEmulator()
        self.stock.uc.mem_map(0x40053000, 0x2000)
        self.target = ProbeEmulator()
        self.target.uc.mem_write(self.base, self.code)
        self.shutdown_calls = 0

        def skip_display_or_shutdown(uc, address, size, user_data):
            if address in (0xaf90, 0xf750):
                if address == 0xf750:
                    self.shutdown_calls += 1
                uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

        self.stock.uc.hook_add(UC_HOOK_CODE, skip_display_or_shutdown)

    def compare(self, voltage, sample, charging):
        adc = sample / 2.0
        self.shutdown_calls = 0
        self.stock.uc.mem_write(0x40053810, struct.pack(
            "<H", 0 if charging else 0x400))
        self.stock.uc.mem_write(0x1fff852c + 12, struct.pack("<f", adc))
        self.stock.uc.mem_write(0x1fff8488, struct.pack("<f", voltage))
        self.stock.uc.mem_write(0x1fff8484, b"\x00\x00")
        self.target.uc.mem_write(STATE, struct.pack("<fIBBxx",
                                                    voltage, 0, 0, 0))
        self.stock.call(0xf9e8)
        self.target.uc.reg_write(UC_ARM_REG_S0, struct.unpack(
            "<I", struct.pack("<f", adc))[0])
        self.target.call(self.symbols["gen2_battery_poll"],
                         r0=STATE, r1=int(charging), r2=500)
        stock_voltage = struct.unpack("<f", self.stock.uc.mem_read(
            0x1fff8488, 4))[0]
        target_voltage = struct.unpack("<f", self.target.uc.mem_read(
            STATE, 4))[0]
        self.assertAlmostEqual(target_voltage, stock_voltage, places=5)
        self.assertEqual(self.target.uc.mem_read(STATE + 8, 1)[0],
                         self.stock.uc.mem_read(0x1fff8484, 1)[0])
        self.assertEqual(self.target.uc.mem_read(STATE + 9, 1)[0],
                         self.stock.uc.mem_read(0x1fff8485, 1)[0])
        self.assertEqual(self.shutdown_calls,
                         self.target.uc.mem_read(STATE + 9, 1)[0])

    def test_discharge_levels_match_stock(self):
        for voltage in (3.0, 3.2, 3.45, 3.7, 3.94, 3.95, 4.0,
                        4.19, 4.2, 4.21, 4.3):
            with self.subTest(voltage=voltage):
                self.compare(voltage, voltage, False)

    def test_filter_and_charge_animation_match_stock(self):
        self.compare(3.7, 3.5, False)
        self.compare(3.7, 3.5, True)

    def test_low_voltage_shutdown_threshold_matches_stock(self):
        for voltage, sample, charging in (
                (3.10, 3.10, False), (3.19, 3.19, False),
                (3.20, 3.20, False), (3.21, 3.21, False),
                (3.19, 3.19, True), (3.22, 3.00, False)):
            with self.subTest(voltage=voltage, sample=sample,
                              charging=charging):
                self.compare(voltage, sample, charging)


if __name__ == "__main__":
    unittest.main()
