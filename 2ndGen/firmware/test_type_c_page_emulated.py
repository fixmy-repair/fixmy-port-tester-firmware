"""Compare the reconstructed Type-C result rows with stock Thumb execution."""

import shutil
import struct
import subprocess
import unittest
from pathlib import Path

from build_probe import BUILD, read_elf
from emulate_probe import (
    ProbeEmulator, STOCK_UI, c_string, UC_ARM_REG_LR, UC_ARM_REG_PC,
    UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3,
    UC_ARM_REG_SP, UC_HOOK_CODE,
)

HERE = Path(__file__).resolve().parent
PAINTER = 0x20013000
SCAN = 0x20013100
FILL = 0x21000
TEXT = 0x21010
AVERAGES_OFFSET = 484
STATES_OFFSET = 564


class TypeCPageTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        gcc = shutil.which("arm-none-eabi-gcc")
        if gcc is None:
            raise RuntimeError("GNU Arm Embedded Toolchain is required")
        BUILD.mkdir(exist_ok=True)
        elf = BUILD / "type-c-page.elf"
        subprocess.run([
            gcc, "-mcpu=cortex-m4", "-mthumb", "-mfpu=fpv4-sp-d16",
            "-mfloat-abi=hard", "-Os", "-std=c11", "-Wall", "-Wextra",
            "-Werror", "-ffreestanding", "-fno-builtin", "-nostdlib",
            "-T", str(HERE / "scan_model.ld"),
            str(HERE / "type_c_page.c"), str(HERE / "lcd_text.c"),
            str(HERE / "lcd_draw.c"), str(HERE / "lcd_transport.c"),
            "-lgcc", "-o", str(elf),
        ], check=True)
        cls.base, cls.code, cls.symbols = read_elf(elf)

    def setUp(self):
        self.emulator = ProbeEmulator()
        self.emulator.uc.mem_write(self.base, self.code)
        self.emulator.uc.mem_write(PAINTER, struct.pack("<3I",
                                                 FILL | 1, TEXT | 1, 0))
        self.emulator.uc.mem_write(SCAN, bytes(584))
        self.events = []
        self.emulator.uc.hook_add(UC_HOOK_CODE, self.paint)
        for slot in range(20):
            value = 0.1 + slot * 0.037
            state = slot % 4
            self.emulator.uc.mem_write(
                SCAN + AVERAGES_OFFSET + slot * 4,
                struct.pack("<f", value))
            self.emulator.uc.mem_write(SCAN + STATES_OFFSET + slot,
                                       bytes((state,)))
            position = slot + 11 if slot < 10 else slot - 9
            self.emulator.set_result(position, state, value)

    def paint(self, uc, address, size, user_data):
        if address not in (FILL, TEXT):
            return
        sp = uc.reg_read(UC_ARM_REG_SP)
        r0, r1, r2, r3 = (uc.reg_read(reg) for reg in
                          (UC_ARM_REG_R0, UC_ARM_REG_R1,
                           UC_ARM_REG_R2, UC_ARM_REG_R3))
        if address == FILL:
            color = struct.unpack("<I", uc.mem_read(sp, 4))[0]
            self.events.append(("fill", r0, r1, r2, r3, color))
        else:
            fg, bg = struct.unpack("<2I", uc.mem_read(sp, 8))
            self.events.append(("text", r0, r1, c_string(uc, r2),
                                r3, fg, bg))
        uc.reg_write(UC_ARM_REG_R0, 1)
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    def test_stock_rows_and_states(self):
        STOCK_UI[0xA1CC] = "image"
        STOCK_UI[0xAF90] = "battery"
        STOCK_UI.pop(0xAB6C, None)
        try:
            stock = list(self.emulator.call(0xAB6C,
                                            max_instructions=100000))
        finally:
            STOCK_UI[0xAB6C] = "type_c"
            STOCK_UI.pop(0xA1CC, None)
            STOCK_UI.pop(0xAF90, None)
        self.emulator.call(self.symbols["gen2_type_c_page_plan"],
                           r0=PAINTER, r1=SCAN, r2=2,
                           max_instructions=200000)
        self.assertEqual(self.emulator.uc.reg_read(UC_ARM_REG_R0), 1)
        self.assertEqual(self.events[0],
                         ("fill", 0, 0, 240, 284, 0xffff))
        for row in range(10):
            y = 66 + row * 18
            for x in (75, 140):
                stock_label = next(e for e in stock if e[0] == "text"
                                   and e[1:3] == (x, y))
                new_label = next(e for e in self.events if e[0] == "text"
                                 and e[1:3] == (x, y))
                self.assertEqual(new_label[3], stock_label[3])
            for x in (25, 175):
                stock_state = next(e for e in stock
                                   if e[0] in ("text", "number")
                                   and e[1:3] == (x, y))
                new_state = next(e for e in self.events
                                 if e[0] == "text" and e[1:3] == (x, y))
                if stock_state[0] == "number":
                    self.assertTrue(new_state[3].startswith("0."))
                else:
                    self.assertEqual(new_state[3].strip(),
                                     stock_state[3].strip())
                slot = row if x == 25 else 19 - row
                expected_background = (0x0b95 if slot % 4 in (0, 2)
                                       else 0xf800)
                self.assertEqual(new_state[6], expected_background)


if __name__ == "__main__":
    unittest.main()
