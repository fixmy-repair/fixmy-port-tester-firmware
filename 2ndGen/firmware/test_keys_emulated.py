"""Compare second-generation key GPIO and debounce transitions with stock."""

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
KEYS, BUS = 0x20013000, 0x20013100
READ, WRITE = 0x21000, 0x21010
STOCK_KEYS = 0x1fff84cc
CONFIG_REGISTERS = (0x40053bfc, 0x40053c00, 0x40053c02,
                    0x40053c04, 0x40053c06,
                    0x40053c40, 0x40053c42)


class KeysTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        gcc = shutil.which("arm-none-eabi-gcc")
        if gcc is None:
            raise RuntimeError("GNU Arm Embedded Toolchain is required")
        BUILD.mkdir(exist_ok=True)
        elf = BUILD / "keys.elf"
        subprocess.run([
            gcc, "-mcpu=cortex-m4", "-mthumb", "-Os", "-std=c11",
            "-Wall", "-Wextra", "-Werror", "-ffreestanding",
            "-fno-builtin", "-nostdlib", "-T", str(HERE / "scan_model.ld"),
            str(HERE / "keys.c"), "-lgcc", "-o", str(elf),
        ], check=True)
        cls.base, cls.code, cls.symbols = read_elf(elf)

    def setUp(self) -> None:
        self.stock = ProbeEmulator()
        self.stock.uc.mem_map(0x40053000, 0x2000)
        self.stock.call(0x59ee, r0=0x152c8, r1=0x1fff8000, r2=0x520)
        self.stock.uc.mem_write(0x1fff84ca, b"\x01")
        self.original = bytes(self.stock.uc.mem_read(STOCK_KEYS, 42))
        self.target = ProbeEmulator()
        self.target.uc.mem_write(self.base, self.code)
        self.target.uc.mem_write(BUS,
                                 struct.pack("<3I", READ | 1, WRITE | 1, 0))
        self.target.uc.hook_add(UC_HOOK_CODE, self._io)
        self.regs = {}

    def _io(self, uc, address, size, user_data) -> None:
        if address not in (READ, WRITE):
            return
        register = uc.reg_read(UC_ARM_REG_R0)
        if address == READ:
            uc.reg_write(UC_ARM_REG_R0, self.regs.get(register, 0))
        else:
            self.regs[register] = uc.reg_read(UC_ARM_REG_R1) & 0xffff
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    def target_call(self, name: str, r0: int, r1: int = 0) -> int:
        self.target.call(self.symbols[name], r0=r0, r1=r1)
        return self.target.uc.reg_read(UC_ARM_REG_R0)

    def set_pressed(self, pressed_bits: int) -> None:
        a = (0 if pressed_bits & 1 else 1) | (
            0 if pressed_bits & 2 else 2)
        b = 0 if pressed_bits & 4 else 1
        self.stock.uc.mem_write(0x40053800, struct.pack("<I", a))
        self.stock.uc.mem_write(0x40053810, struct.pack("<I", b))
        self.regs[0x40053800] = a
        self.regs[0x40053810] = b

    def test_initial_records_and_gpio_inputs(self) -> None:
        self.target.uc.mem_write(KEYS, bytes(42))
        self.target_call("gen2_keys_init", KEYS)
        self.assertEqual(bytes(self.target.uc.mem_read(KEYS, 42)),
                         self.original)
        self.stock.call(0xecc8)
        self.assertEqual(self.target_call("gen2_keys_gpio_prepare", BUS), 1)
        for address in CONFIG_REGISTERS:
            with self.subTest(address=hex(address)):
                self.assertEqual(self.regs.get(address, 0), int.from_bytes(
                    self.stock.uc.mem_read(address, 2), "little"))
        for pressed in range(8):
            self.set_pressed(pressed)
            self.assertEqual(self.target_call("gen2_keys_pressed", BUS),
                             pressed)

    def test_all_states_and_input_levels_match_stock_tick(self) -> None:
        for state in range(9):
            for pressed in (0, 1):
                with self.subTest(state=state, pressed=pressed):
                    records = bytearray(self.original)
                    records[4] = state
                    records[5] = 1
                    records[6:8] = b"\x00\x00"
                    records[8:10] = struct.pack("<H", 999)
                    records[10:12] = struct.pack("<H", 199)
                    records[12] = 7
                    records[13] = 9
                    self.stock.uc.mem_write(STOCK_KEYS, bytes(records))
                    self.target.uc.mem_write(KEYS, bytes(records))
                    self.set_pressed(pressed)
                    self.stock.call(0xedb0)
                    self.target_call("gen2_keys_tick", KEYS, pressed)
                    self.assertEqual(bytes(self.target.uc.mem_read(KEYS, 42)),
                                     bytes(self.stock.uc.mem_read(STOCK_KEYS,
                                                                  42)))

    def test_dispatch_gate_matches_stock(self) -> None:
        for state, event in ((0, 1), (3, 2), (2, 1)):
            with self.subTest(state=state, event=event):
                records = bytearray(self.original)
                records[4], records[5] = state, event
                self.stock.uc.mem_write(STOCK_KEYS, bytes(records))
                self.target.uc.mem_write(KEYS, bytes(records))
                self.stock.call(0xed18)
                observed = self.target_call("gen2_key_consume", KEYS)
                self.assertEqual(observed,
                    event if state in (0, 3) else 0)
                self.assertEqual(self.target.uc.mem_read(KEYS + 5, 1),
                                 self.stock.uc.mem_read(STOCK_KEYS + 5, 1))


if __name__ == "__main__":
    unittest.main()
