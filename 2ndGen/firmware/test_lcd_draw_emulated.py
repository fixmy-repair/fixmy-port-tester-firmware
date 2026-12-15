"""Compare LCD address windows and RGB565 fill bytes with stock firmware."""

import shutil
import struct
import subprocess
import unittest
from pathlib import Path

from build_probe import BUILD, read_elf
from emulate_probe import (
    ProbeEmulator, STOCK_UI, UC_ARM_REG_LR, UC_ARM_REG_PC,
    UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_S0,
    UC_HOOK_CODE,
)

HERE = Path(__file__).resolve().parent
BUS = 0x20013000
CALLBACKS = tuple(range(0x21000, 0x21050, 0x10))
ROTATION = 0x1fff848c


class LcdDrawTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        gcc = shutil.which("arm-none-eabi-gcc")
        if gcc is None:
            raise RuntimeError("GNU Arm Embedded Toolchain is required")
        BUILD.mkdir(exist_ok=True)
        elf = BUILD / "lcd-draw.elf"
        subprocess.run([
            gcc, "-mcpu=cortex-m4", "-mthumb", "-mfpu=fpv4-sp-d16",
            "-mfloat-abi=hard", "-Os", "-std=c11",
            "-Wall", "-Wextra", "-Werror", "-ffreestanding", "-fno-builtin",
            "-nostdlib", "-T", str(HERE / "scan_model.ld"),
            str(HERE / "lcd_draw.c"), str(HERE / "lcd_text.c"),
            str(HERE / "lcd_transport.c"),
            "-lgcc", "-o", str(elf),
        ], check=True)
        cls.base, cls.code, cls.symbols = read_elf(elf)

    def setUp(self) -> None:
        self.target = ProbeEmulator()
        self.target.uc.mem_write(self.base, self.code)
        self.target.uc.mem_write(BUS, struct.pack(
            "<6I", *(address | 1 for address in CALLBACKS), 0))
        self.target.uc.hook_add(UC_HOOK_CODE, self._target_io)
        self.bytes = []
        self.pins = []
        self.command_mode = False
        self.ready = True

    def _target_io(self, uc, address, size, user_data) -> None:
        if address not in CALLBACKS:
            return
        index = CALLBACKS.index(address)
        r0 = uc.reg_read(UC_ARM_REG_R0)
        r1 = uc.reg_read(UC_ARM_REG_R1)
        if index == 0:
            self.assertEqual(r0, 0x40020014)
            uc.reg_write(UC_ARM_REG_R0, 0x20 if self.ready else 0)
        elif index == 1:
            self.assertEqual(r0, 0x40020000)
            self.bytes.append(("cmd" if self.command_mode else "data",
                               r1 & 0xff))
        elif index in (2, 3):
            self.pins.append(("set" if index == 2 else "reset", r0, r1))
            if r0 == 1 and r1 == 0x100:
                self.command_mode = index == 2
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    @staticmethod
    def stock_window(x0, y0, x1, y1, rotation):
        stock = ProbeEmulator()
        stock.uc.mem_write(ROTATION, bytes((rotation,)))
        events = []

        def capture(uc, address, size, user_data):
            if address not in (0xa290, 0xa2b0):
                return
            kind = "cmd" if address == 0xa290 else "data"
            events.append((kind, uc.reg_read(UC_ARM_REG_R0) & 0xff))
            uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

        stock.uc.hook_add(UC_HOOK_CODE, capture)
        stock.call(0x9824, r0=x0, r1=y0, r2=x1, r3=y1)
        return events

    @staticmethod
    def stock_fill(x, y, width, height, color, rotation):
        original = STOCK_UI.pop(0x9a40)
        try:
            stock = ProbeEmulator()
            stock.uc.mem_write(ROTATION, bytes((rotation,)))
            observed = []

            def capture(uc, address, size, user_data):
                if address == 0x5380:
                    uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))
                elif address == 0x9824:
                    observed.append(("window", uc.reg_read(UC_ARM_REG_R0),
                                     uc.reg_read(UC_ARM_REG_R1),
                                     uc.reg_read(UC_ARM_REG_R2)))
                    uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))
                elif address == 0x9914:
                    pointer = uc.reg_read(UC_ARM_REG_R0)
                    length = uc.reg_read(UC_ARM_REG_R1)
                    observed.append(("pixels", bytes(uc.mem_read(pointer,
                                                                    length))))
                    uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

            stock.uc.hook_add(UC_HOOK_CODE, capture)
            stock.call(0x9a40, r0=x, r1=y, r2=x + width,
                       r3=y + height, stack_args=(color,))
            return observed
        finally:
            STOCK_UI[0x9a40] = original

    def test_address_window_all_rotations(self) -> None:
        for rotation in range(4):
            with self.subTest(rotation=rotation):
                self.bytes.clear()
                self.target.call(self.symbols["gen2_lcd_window"],
                                 r0=BUS, r1=7, r2=11, r3=9,
                                 stack_args=(13, rotation, 4))
                self.assertEqual(self.target.uc.reg_read(UC_ARM_REG_R0), 1)
                self.assertEqual(self.bytes,
                                 self.stock_window(7, 11, 9, 13, rotation))

    def test_rectangle_pixel_order_matches_stock(self) -> None:
        for rotation in (0, 1, 2, 3):
            with self.subTest(rotation=rotation):
                self.bytes.clear()
                self.pins.clear()
                self.target.call(self.symbols["gen2_lcd_fill_rect"],
                                 r0=BUS, r1=7, r2=11, r3=3,
                                 stack_args=(2, 0x7e41, rotation, 4))
                self.assertEqual(self.target.uc.reg_read(UC_ARM_REG_R0), 1)
                expected = self.stock_window(7, 11, 9, 12, rotation)
                stock_fill = self.stock_fill(7, 11, 3, 2, 0x7e41, rotation)
                self.assertEqual(self.bytes[:len(expected)], expected)
                self.assertEqual(bytes(value for _, value in
                                       self.bytes[len(expected):]),
                                 stock_fill[-1][1])
                self.assertEqual(stock_fill[0][:3], ("window", 7, 11))
                self.assertEqual(self.pins[-1], ("reset", 1, 0x20))

    def test_invalid_rectangle_has_no_bus_activity(self) -> None:
        self.target.call(self.symbols["gen2_lcd_fill_rect"],
                         r0=BUS, r1=238, r2=0, r3=3,
                         stack_args=(1, 0xffff, 0, 4))
        self.assertEqual(self.target.uc.reg_read(UC_ARM_REG_R0), 0)
        self.assertEqual(self.bytes, [])
        self.assertEqual(self.pins, [])

    def test_stock_ascii_glyph_pixels_all_four_sizes(self) -> None:
        for height in (12, 16, 24, 32):
            with self.subTest(height=height):
                self.bytes.clear()
                stock = ProbeEmulator()
                colors = []

                def capture(uc, address, size, user_data):
                    if address == 0x9824:
                        uc.reg_write(UC_ARM_REG_PC,
                                     uc.reg_read(UC_ARM_REG_LR))
                    elif address == 0xa272:
                        colors.append(uc.reg_read(UC_ARM_REG_R0) & 0xffff)
                        uc.reg_write(UC_ARM_REG_PC,
                                     uc.reg_read(UC_ARM_REG_LR))

                stock.uc.hook_add(UC_HOOK_CODE, capture)
                stock.call(0x9e88, r0=5, r1=7, r2=ord("A"), r3=0x7e41,
                           stack_args=(0x1234, height, 0),
                           max_instructions=200000)
                self.target.call(self.symbols["gen2_lcd_draw_char"],
                                 r0=BUS, r1=5, r2=7, r3=ord("A"),
                                 stack_args=(height, 0x7e41, 0x1234,
                                             0, 0, 4),
                                 max_instructions=500000)
                self.assertEqual(self.target.uc.reg_read(UC_ARM_REG_R0), 1)
                window = self.stock_window(5, 7, 5 + height // 2 - 1,
                                           7 + height - 1, 0)
                self.assertEqual(self.bytes[:len(window)], window)
                pixels = self.bytes[len(window):]
                result = [pixels[i][1] << 8 | pixels[i + 1][1]
                          for i in range(0, len(pixels), 2)]
                self.assertEqual(result, colors)

    def test_transparent_glyph_pixel_positions_match_stock(self) -> None:
        stock = ProbeEmulator()
        points = []

        def capture(uc, address, size, user_data):
            if address == 0x9824:
                uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))
            elif address == 0x99d8:
                points.append((uc.reg_read(UC_ARM_REG_R0),
                               uc.reg_read(UC_ARM_REG_R1),
                               uc.reg_read(UC_ARM_REG_R2) & 0xffff))
                uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

        stock.uc.hook_add(UC_HOOK_CODE, capture)
        stock.call(0x9e88, r0=5, r1=7, r2=ord("A"), r3=0x7e41,
                   stack_args=(0x1234, 12, 1), max_instructions=200000)
        self.target.call(self.symbols["gen2_lcd_draw_char"],
                         r0=BUS, r1=5, r2=7, r3=ord("A"),
                         stack_args=(12, 0x7e41, 0x1234, 1, 0, 4),
                         max_instructions=500000)
        self.assertEqual(self.target.uc.reg_read(UC_ARM_REG_R0), 1)
        initial_window = self.stock_window(5, 7, 10, 18, 0)
        self.assertEqual(self.bytes[:len(initial_window)], initial_window)
        pixel_events = self.bytes[len(initial_window):]
        self.assertEqual(len(pixel_events), len(points) * 13)
        decoded = []
        for offset in range(0, len(pixel_events), 13):
            event = pixel_events[offset:offset + 13]
            self.assertEqual(event[0], ("cmd", 0x2a))
            self.assertEqual(event[5], ("cmd", 0x2b))
            self.assertEqual(event[10], ("cmd", 0x2c))
            x = event[1][1] << 8 | event[2][1]
            y = event[6][1] << 8 | event[7][1]
            color = event[11][1] << 8 | event[12][1]
            decoded.append((x, y, color))
        self.assertEqual(decoded, points)

    def test_voltage_format_matches_stock_numeric_characters(self) -> None:
        output = 0x20013200
        for volts in (0.394, 0.849, 1.071, 2.707):
            with self.subTest(volts=volts):
                stock = ProbeEmulator()
                characters = []

                def capture(uc, address, size, user_data):
                    if address == 0x9e88:
                        characters.append((uc.reg_read(UC_ARM_REG_R0),
                                           uc.reg_read(UC_ARM_REG_R1),
                                           uc.reg_read(UC_ARM_REG_R2) & 0xff))
                        uc.reg_write(UC_ARM_REG_PC,
                                     uc.reg_read(UC_ARM_REG_LR))

                stock.uc.hook_add(UC_HOOK_CODE, capture)
                bits = struct.unpack("<I", struct.pack("<f", volts))[0]
                stock.uc.reg_write(UC_ARM_REG_S0, bits)
                original = STOCK_UI.pop(0xa118)
                try:
                    stock.call(0xa118, r0=20, r1=30, r2=4, r3=0xffff,
                               stack_args=(0, 16))
                finally:
                    STOCK_UI[0xa118] = original
                self.target.uc.reg_write(UC_ARM_REG_S0, bits)
                self.target.call(self.symbols["gen2_lcd_format_voltage3"],
                                 r0=output)
                self.assertEqual(self.target.uc.reg_read(UC_ARM_REG_R0), 1)
                text = bytes(self.target.uc.mem_read(output, 6))
                self.assertEqual(len(characters), 5)
                self.assertEqual(text[:5],
                                 bytes(character for _, _, character in
                                       characters))
                self.assertEqual([x for x, _, _ in characters],
                                 [20, 28, 36, 44, 52])


if __name__ == "__main__":
    unittest.main()
