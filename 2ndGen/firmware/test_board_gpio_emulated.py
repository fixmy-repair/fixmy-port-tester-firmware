"""Compare standalone board startup GPIO with stock early-main behavior."""

import shutil
import struct
import subprocess
import unittest
from pathlib import Path

from build_probe import BUILD, read_elf
from emulate_probe import (
    ProbeEmulator, STOCK_UI, UC_ARM_REG_LR, UC_ARM_REG_PC,
    UC_ARM_REG_R0, UC_ARM_REG_SP, UC_HOOK_CODE,
)
from unicorn import UC_HOOK_MEM_WRITE

HERE = Path(__file__).resolve().parent
BUS, CONFIG = 0x20013000, 0x20013100
READ, WRITE = 0x21000, 0x21010
REGISTERS = ((0x40053bfc, 2), (0x40053c00, 2), (0x40053c02, 2),
             (0x40053c44, 2), (0x40053c46, 2),
             (0x40053c48, 2), (0x40053c4a, 2),
             (0x40053c68, 2), (0x40053c6a, 2),
             (0x4005381a, 2), (0x40053818, 2))


class BoardGpioTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        gcc = shutil.which("arm-none-eabi-gcc")
        if gcc is None:
            raise RuntimeError("GNU Arm Embedded Toolchain is required")
        BUILD.mkdir(exist_ok=True)
        elf = BUILD / "board-gpio.elf"
        subprocess.run([
            gcc, "-mcpu=cortex-m4", "-mthumb", "-Os", "-std=c11",
            "-Wall", "-Wextra", "-Werror", "-ffreestanding",
            "-fno-builtin", "-nostdlib", "-T", str(HERE / "scan_model.ld"),
            str(HERE / "board_gpio.c"), "-lgcc", "-o", str(elf),
        ], check=True)
        cls.base, cls.code, cls.symbols = read_elf(elf)

    def setUp(self) -> None:
        self.stock = ProbeEmulator()
        self.stock.uc.mem_map(0x40053000, 0x2000)
        self.target = ProbeEmulator()
        self.target.uc.mem_write(self.base, self.code)
        self.target.uc.mem_write(BUS,
                                 struct.pack("<3I", READ | 1, WRITE | 1, 0))
        self.target.uc.hook_add(UC_HOOK_CODE, self._io)
        self.regs = {}
        self.stock_writes = []
        self.target_writes = []

        def capture_stock(uc, access, address, width, value, user_data):
            if 0x40053000 <= address < 0x40055000:
                self.stock_writes.append((address, width, value))

        self.stock.uc.hook_add(UC_HOOK_MEM_WRITE, capture_stock)

    def _io(self, uc, address, size, user_data) -> None:
        if address not in (READ, WRITE):
            return
        register = uc.reg_read(UC_ARM_REG_R0)
        if address == READ:
            uc.reg_write(UC_ARM_REG_R0, self.regs.get(register, 0))
        else:
            from unicorn.arm_const import UC_ARM_REG_R1
            value = uc.reg_read(UC_ARM_REG_R1) & 0xffff
            self.regs[register] = value
            self.target_writes.append((register, 2, value))
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    def call_target(self, name: str) -> int:
        self.target.call(self.symbols[name], r0=BUS)
        return self.target.uc.reg_read(UC_ARM_REG_R0)

    def stock_early(self) -> None:
        reached = []

        def stop_at_task_setup(uc, address, size, user_data) -> None:
            if address == 0xc700:
                uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))
            elif address == 0xfc6c:
                reached.append(True)
                uc.emu_stop()

        self.stock.uc.hook_add(UC_HOOK_CODE, stop_at_task_setup)
        self.stock.uc.reg_write(UC_ARM_REG_SP, 0x2001c3f0)
        self.stock.uc.reg_write(UC_ARM_REG_LR, 0x30001)
        selectors = {address: STOCK_UI.pop(address)
                     for address in (0xb614, 0xb678)}
        try:
            self.stock.uc.emu_start(0xf6b5, 0, count=30000)
        finally:
            STOCK_UI.update(selectors)
        self.assertEqual(reached, [True])

    def compare_registers(self) -> None:
        for address, width in REGISTERS:
            with self.subTest(address=hex(address)):
                expected = int.from_bytes(self.stock.uc.mem_read(
                    address, width), "little")
                self.assertEqual(self.regs.get(address, 0), expected)

    def test_early_main_gpio_and_task_start(self) -> None:
        self.stock_early()
        self.assertEqual(self.call_target("gen2_board_gpio_early"), 1)
        self.assertEqual(len(self.stock_writes), 36)
        self.assertEqual(self.target_writes, self.stock_writes)
        self.compare_registers()
        self.assertEqual(self.regs[0x40053c00], 0x44)
        self.assertEqual(self.regs[0x40053c44], 0x66)
        self.assertEqual(self.regs[0x40053c68], 0x44)

        self.stock.uc.mem_write(CONFIG, bytes((1, 0, 0, 0, 1, 2, 1, 0)))
        selectors = {0xb614: STOCK_UI.pop(0xb614)}
        try:
            self.stock.call(0xb404, r0=1, r1=4, r2=CONFIG)
            self.stock.call(0xb614, r0=1, r1=4)
        finally:
            STOCK_UI.update(selectors)
        self.assertEqual(self.call_target("gen2_board_gpio_task_start"), 1)
        self.assertEqual(self.target_writes, self.stock_writes)
        self.compare_registers()
        self.assertEqual(self.regs[0x40053c48], 0x66)

    def test_pa0_button_input_matches_stock(self) -> None:
        for level in (0, 1):
            self.stock.uc.mem_write(0x40053800, struct.pack("<I", level))
            self.regs[0x40053800] = level
            self.stock.call(0xb33c, r0=0, r1=1)
            expected = self.stock.uc.reg_read(UC_ARM_REG_R0)
            self.assertEqual(self.call_target("gen2_board_button_high"),
                             expected)

    def test_power_release_gpio_matches_stock_shutdown_entry(self) -> None:
        reached = []

        def stop_after_power_release(uc, address, size, user_data) -> None:
            if address == 0xe490:
                reached.append(True)
                uc.emu_stop()

        self.stock.uc.hook_add(UC_HOOK_CODE, stop_after_power_release)
        selectors = {address: STOCK_UI.pop(address)
                     for address in (0xb614, 0xb678)}
        try:
            self.stock.uc.reg_write(UC_ARM_REG_SP, 0x2001c3f0)
            self.stock.uc.reg_write(UC_ARM_REG_LR, 0x30001)
            self.stock.uc.emu_start(0xf751, 0, count=10000)
        finally:
            STOCK_UI.update(selectors)
        self.assertEqual(reached, [True])
        self.assertEqual(self.call_target("gen2_board_power_release"), 1)
        for address in (0x4005381a, 0x40053818):
            self.assertEqual(self.regs[address], int.from_bytes(
                self.stock.uc.mem_read(address, 2), "little"), hex(address))

    def test_lcd_gpio_setup_matches_stock_final_registers(self) -> None:
        addresses = (0x40053bfc, 0x40053c64, 0x40053c66,
                     0x40053d48, 0x40053d4a, 0x40053c60,
                     0x40053c62, 0x40053c54, 0x40053c56)
        for seed in (0, 0xffff):
            with self.subTest(seed=seed):
                self.regs = {address: seed for address in addresses}
                for address in addresses:
                    self.stock.uc.mem_write(address,
                                            struct.pack("<H", seed))
                self.stock_writes.clear()
                self.target_writes.clear()
                self.stock.call(0x9ab0)
                self.assertEqual(self.call_target("gen2_board_gpio_lcd"), 1)
                self.assertEqual(self.target_writes, self.stock_writes)
                for address in addresses:
                    self.assertEqual(
                        self.regs[address],
                        int.from_bytes(self.stock.uc.mem_read(address, 2),
                                       "little"), hex(address))

    def test_buzzer_pb4_setup_matches_stock(self) -> None:
        addresses = (0x40053bfc, 0x40053c50, 0x40053c52,
                     0x4005381a)
        for address in addresses:
            self.regs[address] = 0
        self.stock.uc.mem_write(CONFIG, bytes((1, 0, 0, 0, 1, 2, 1, 0)))
        selector = STOCK_UI.pop(0xb614)
        try:
            self.stock.call(0xb404, r0=1, r1=0x10, r2=CONFIG)
            self.stock.call(0xb614, r0=1, r1=0x10)
        finally:
            STOCK_UI[0xb614] = selector
        self.assertEqual(self.call_target("gen2_board_gpio_buzzer"), 1)
        for address in addresses:
            self.assertEqual(self.regs[address], int.from_bytes(
                self.stock.uc.mem_read(address, 2), "little"), hex(address))


if __name__ == "__main__":
    unittest.main()
