"""Compare the standalone Lightning result page with stock Thumb output."""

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
LIGHTNING_RESULTS = 0x1FFF8118


class LightningPageTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        gcc = shutil.which("arm-none-eabi-gcc")
        if gcc is None:
            raise RuntimeError("GNU Arm Embedded Toolchain is required")
        BUILD.mkdir(exist_ok=True)
        elf = BUILD / "lightning-page.elf"
        subprocess.run([
            gcc, "-mcpu=cortex-m4", "-mthumb", "-mfpu=fpv4-sp-d16",
            "-mfloat-abi=hard", "-Os", "-std=c11", "-Wall", "-Wextra",
            "-Werror", "-ffreestanding", "-fno-builtin", "-nostdlib",
            "-T", str(HERE / "scan_model.ld"),
            str(HERE / "lightning_page.c"), str(HERE / "scan_model.c"),
            str(HERE / "lcd_text.c"), str(HERE / "lcd_draw.c"),
            str(HERE / "lcd_transport.c"), "-lgcc", "-o", str(elf),
        ], check=True)
        cls.base, cls.code, cls.symbols = read_elf(elf)

    def setUp(self):
        self.emulator = ProbeEmulator()
        self.emulator.uc.mem_write(self.base, self.code)
        self.emulator.uc.mem_write(PAINTER, struct.pack("<3I",
                                                 FILL | 1, TEXT | 1, 0))
        self.emulator.uc.mem_write(SCAN, bytes(208))
        self.events = []
        self.emulator.uc.hook_add(UC_HOOK_CODE, self.paint)
        for slot in range(7):
            value = 0.5 + slot * 0.07
            state = slot % 4
            self.emulator.uc.mem_write(SCAN + 172 + slot * 4,
                                       struct.pack("<f", value))
            self.emulator.uc.mem_write(SCAN + 200 + slot, bytes((state,)))
            record = LIGHTNING_RESULTS + slot * 0x20
            self.emulator.uc.mem_write(record + 0x1C,
                                       struct.pack("<f", value))
            self.emulator.uc.mem_write(record + 0x20, bytes((state,)))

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

    def test_result_rows_and_state_colors(self):
        STOCK_UI[0xA1CC] = "image"
        STOCK_UI[0xAF90] = "battery"
        try:
            stock = list(self.emulator.call(0xA32C,
                                            max_instructions=100000))
        finally:
            STOCK_UI.pop(0xA1CC, None)
            STOCK_UI.pop(0xAF90, None)
        self.emulator.call(self.symbols["gen2_lightning_page_plan"],
                           r0=PAINTER, r1=SCAN, r2=2,
                           max_instructions=200000)
        self.assertEqual(self.emulator.uc.reg_read(UC_ARM_REG_R0), 1)
        self.assertEqual(self.events[0],
                         ("fill", 0, 0, 240, 284, 0xffff))
        for slot in range(7):
            label_y = 78 + slot * 25
            value_y = label_y + 2
            stock_label = next(e for e in stock if e[0] == "text"
                               and e[1:3] == (20, label_y))
            new_label = next(e for e in self.events if e[0] == "text"
                             and e[1:3] == (20, label_y))
            self.assertEqual(new_label[3], stock_label[3])
            stock_value = next(e for e in stock
                               if e[0] in ("text", "number")
                               and e[1:3] == (160, value_y))
            new_value = next(e for e in self.events if e[0] == "text"
                             and e[1:3] == (160, value_y))
            if stock_value[0] == "number":
                self.assertTrue(new_value[3].startswith("0."))
            else:
                self.assertEqual(new_value[3].strip(),
                                 stock_value[3].strip())
            self.assertEqual(new_value[6],
                             0x0b95 if slot % 4 in (0, 2) else 0xf800)


if __name__ == "__main__":
    unittest.main()
