"""Compare LCD SPI byte and command/data control order against stock."""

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
BUFFER = 0x20013100
CALLBACKS = tuple(range(0x21000, 0x21050, 0x10))


class LcdTransportTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        gcc = shutil.which("arm-none-eabi-gcc")
        if gcc is None:
            raise RuntimeError("GNU Arm Embedded Toolchain is required")
        BUILD.mkdir(exist_ok=True)
        elf = BUILD / "lcd-transport.elf"
        subprocess.run([
            gcc, "-mcpu=cortex-m4", "-mthumb", "-Os", "-std=c11",
            "-Wall", "-Wextra", "-Werror", "-ffreestanding",
            "-fno-builtin", "-nostdlib", "-T", str(HERE / "scan_model.ld"),
            str(HERE / "lcd_transport.c"), "-lgcc", "-o", str(elf),
        ], check=True)
        cls.base, cls.code, cls.symbols = read_elf(elf)

    def setUp(self) -> None:
        self.target = ProbeEmulator()
        self.target.uc.mem_write(self.base, self.code)
        self.target.uc.mem_write(BUS, struct.pack(
            "<6I", *(address | 1 for address in CALLBACKS), 0))
        self.target.uc.hook_add(UC_HOOK_CODE, self._target_io)
        self.target_trace = []
        self.ready = 0x20

    def _target_io(self, uc, address, size, user_data) -> None:
        if address not in CALLBACKS:
            return
        index = CALLBACKS.index(address)
        r0, r1 = uc.reg_read(UC_ARM_REG_R0), uc.reg_read(UC_ARM_REG_R1)
        if index == 0:
            self.assertEqual(r0, 0x40020014)
            uc.reg_write(UC_ARM_REG_R0, self.ready)
        elif index == 1:
            self.assertEqual(r0, 0x40020000)
            self.target_trace.append(("spi", r1 & 0xff))
        elif index in (2, 3):
            self.target_trace.append(("set" if index == 2 else "reset",
                                      r0, r1 & 0xffff))
        else:
            self.target_trace.append(("settle",))
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    def test_stock_spi3_byte_and_bounded_timeout(self) -> None:
        stock = ProbeEmulator()
        stock.uc.mem_map(0x40020000, 0x1000)
        stock.uc.mem_write(0x40020014, struct.pack("<I", 0x20))
        stock.call(0xC248, r0=0x5a, max_instructions=10000)
        self.target.call(self.symbols["gen2_lcd_spi_byte"],
                         r0=BUS, r1=0x5a, r2=10)
        self.assertEqual(self.target.uc.reg_read(UC_ARM_REG_R0), 1)
        self.assertEqual(self.target_trace, [("spi", 0x5a)])
        self.assertEqual(stock.uc.mem_read(0x40020000, 4),
                         struct.pack("<I", 0x5a))
        self.ready = 0
        self.target_trace.clear()
        self.target.call(self.symbols["gen2_lcd_spi_byte"],
                         r0=BUS, r1=0xa5, r2=3)
        self.assertEqual(self.target.uc.reg_read(UC_ARM_REG_R0), 0)
        self.assertEqual(self.target_trace, [])

    def test_stock_command_and_data_control_order(self) -> None:
        stock = ProbeEmulator()
        stock_trace = []

        def stock_io(uc, address, size, user_data) -> None:
            if address == 0xB614 or address == 0xB678:
                stock_trace.append(("set" if address == 0xB614 else "reset",
                                    uc.reg_read(UC_ARM_REG_R0),
                                    uc.reg_read(UC_ARM_REG_R1) & 0xffff))
            elif address == 0xC248:
                stock_trace.append(("spi", uc.reg_read(UC_ARM_REG_R0) & 0xff))
            elif address == 0xE702:
                stock_trace.append(("settle",))
            else:
                return
            uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

        stock.uc.hook_add(UC_HOOK_CODE, stock_io)
        for name, stock_address in (("gen2_lcd_command", 0xA290),
                                    ("gen2_lcd_data", 0xA284)):
            for value in (0x2a, 0xff):
                with self.subTest(name=name, value=value):
                    stock_trace.clear()
                    self.target_trace.clear()
                    stock.call(stock_address, r0=value)
                    self.target.call(self.symbols[name], r0=BUS, r1=value,
                                     r2=10)
                    self.assertEqual(self.target.uc.reg_read(UC_ARM_REG_R0),
                                     1)
                    self.assertEqual(self.target_trace, stock_trace)

    def test_stock_pixel_stream_byte_order(self) -> None:
        stock = ProbeEmulator()
        observed = []

        def record_byte(uc, address, size, user_data) -> None:
            if address == 0xC248:
                observed.append(uc.reg_read(UC_ARM_REG_R0) & 0xff)
                uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

        stock.uc.hook_add(UC_HOOK_CODE, record_byte)
        payload = bytes((0x12, 0xa5, 0x00, 0xff))
        stock.uc.mem_write(0x1FFF9000, payload)
        self.target.uc.mem_write(BUFFER, payload)
        stock.call(0x9914, r0=0x1FFF9000, r1=len(payload))
        self.target.call(self.symbols["gen2_lcd_stream"],
                         r0=BUS, r1=BUFFER, r2=len(payload), r3=10)
        self.assertEqual(self.target.uc.reg_read(UC_ARM_REG_R0), 1)
        self.assertEqual([row[1] for row in self.target_trace], observed)

    def test_direct_pf2_control_matches_stock_gpio_addresses(self) -> None:
        self.target.uc.mem_map(0x40053000, 0x2000)
        writes = []

        def capture(uc, access, address, width, value, user_data):
            if 0x40053800 <= address < 0x40053900:
                writes.append((address, width, value))

        self.target.uc.hook_add(UC_HOOK_MEM_WRITE, capture)
        self.target.call(self.symbols["gen2_lcd_direct_transport"], r0=BUS)
        set_pin, reset_pin = struct.unpack(
            "<2I", self.target.uc.mem_read(BUS + 8, 8))
        self.target.call(set_pin & ~1, r0=5, r1=4, r2=0)
        self.target.call(reset_pin & ~1, r0=5, r1=4, r2=0)
        self.assertEqual(writes, [(0x4005385a, 2, 4),
                                  (0x40053858, 2, 4)])


if __name__ == "__main__":
    unittest.main()
