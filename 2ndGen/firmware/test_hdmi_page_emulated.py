"""Check the standalone HDMI diagnostic's channel labels and result states."""

import shutil
import struct
import subprocess
import unittest
from pathlib import Path

from build_probe import BUILD, read_elf
from emulate_probe import (
    ProbeEmulator, c_string, UC_ARM_REG_LR, UC_ARM_REG_PC,
    UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2,
    UC_ARM_REG_R3, UC_ARM_REG_SP, UC_HOOK_CODE,
)

HERE = Path(__file__).resolve().parent
PAINTER = 0x20013000
SCAN = 0x20013100
FILL = 0x21000
TEXT = 0x21010
AVERAGES_OFFSET = 4 + 20 * 4 + 100 * 4
STATES_OFFSET = AVERAGES_OFFSET + 20 * 4


class HdmiPageTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        gcc = shutil.which("arm-none-eabi-gcc")
        if gcc is None:
            raise RuntimeError("GNU Arm Embedded Toolchain is required")
        BUILD.mkdir(exist_ok=True)
        elf = BUILD / "hdmi-page.elf"
        subprocess.run([
            gcc, "-mcpu=cortex-m4", "-mthumb", "-mfpu=fpv4-sp-d16",
            "-mfloat-abi=hard", "-Os", "-std=c11", "-Wall", "-Wextra",
            "-Werror", "-ffreestanding", "-fno-builtin", "-nostdlib",
            "-T", str(HERE / "scan_model.ld"),
            str(HERE / "hdmi_page.c"), str(HERE / "hdmi_pin_map.c"),
            str(HERE / "scan_model.c"),
            str(HERE / "lcd_text.c"), str(HERE / "lcd_draw.c"),
            str(HERE / "lcd_transport.c"), "-lgcc", "-o", str(elf),
        ], check=True)
        cls.base, cls.code, cls.symbols = read_elf(elf)

    def setUp(self) -> None:
        self.emulator = ProbeEmulator()
        self.emulator.uc.mem_write(self.base, self.code)
        self.emulator.uc.mem_write(PAINTER, struct.pack("<3I",
                                                 FILL | 1, TEXT | 1, 0))
        self.emulator.uc.mem_write(SCAN, bytes(584))
        for position in range(1, 21):
            slot = position + 9 if position <= 10 else position - 11
            self.emulator.uc.mem_write(
                SCAN + AVERAGES_OFFSET + slot * 4,
                struct.pack("<f", position * 0.125))
        self.set_state(3, 1)
        self.set_state(8, 2)
        self.set_state(13, 3)
        self.events = []
        self.fail_fill = False
        self.emulator.uc.hook_add(UC_HOOK_CODE, self._paint)

    def set_state(self, position, state):
        slot = position + 9 if position <= 10 else position - 11
        self.emulator.uc.mem_write(SCAN + STATES_OFFSET + slot,
                                   bytes((state,)))

    def _paint(self, uc, address, size, user_data):
        if address not in (FILL, TEXT):
            return
        sp = uc.reg_read(UC_ARM_REG_SP)
        extra = struct.unpack("<3I", uc.mem_read(sp, 12))
        r0, r1, r2, r3 = (uc.reg_read(reg) for reg in
                          (UC_ARM_REG_R0, UC_ARM_REG_R1,
                           UC_ARM_REG_R2, UC_ARM_REG_R3))
        if address == FILL:
            self.events.append(("fill", r0, r1, r2, r3, extra[0]))
            uc.reg_write(UC_ARM_REG_R0, 0 if self.fail_fill else 1)
        else:
            self.events.append(("text", r0, r1, c_string(uc, r2),
                                r3, extra[0], extra[1]))
            uc.reg_write(UC_ARM_REG_R0, 1)
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    def draw(self, raw):
        self.events.clear()
        self.emulator.call(self.symbols["gen2_hdmi_page_plan"],
                           r0=PAINTER, r1=SCAN, r2=raw,
                           max_instructions=200000)
        return self.emulator.uc.reg_read(UC_ARM_REG_R0)

    def draw_pins(self):
        self.events.clear()
        self.emulator.call(self.symbols["gen2_hdmi_pin_page_plan"],
                           r0=PAINTER, r1=SCAN,
                           max_instructions=200000)
        return self.emulator.uc.reg_read(UC_ARM_REG_R0)

    def row(self, position, result=False):
        x = 7 if position <= 10 else 125
        y = 52 + ((position - 1) % 10) * 18
        if result:
            x += 32
        return next(event for event in self.events
                    if event[0] == "text" and event[1:3] == (x, y))

    def test_provisional_page_has_all_channels_and_stock_states(self):
        self.assertEqual(self.draw(0), 1)
        self.assertEqual(self.events[0],
                         ("fill", 0, 0, 240, 284, 0xffff))
        self.assertEqual(self.events[1][3], "HDMI PROBE")
        self.assertEqual(self.events[-1][3], "PIN MAP PENDING")
        self.assertEqual(len(self.events), 45)
        for position in range(1, 21):
            self.assertEqual(self.row(position)[3], f"S{position:02d}")
        self.assertEqual(self.row(1, True)[3], "0.125")
        self.assertEqual(self.row(11, True)[3], "1.375")
        self.assertEqual(self.row(3, True)[3:6], ("OL", 16, 0xf800))
        self.assertEqual(self.row(8, True)[3:6], ("OL", 16, 0x0b95))
        self.assertEqual(self.row(13, True)[3:6], ("GND", 16, 0xf800))

    def test_raw_view_preserves_averages_for_classified_states(self):
        self.assertEqual(self.draw(1), 1)
        self.assertEqual(self.events[1][3], "HDMI RAW")
        self.assertEqual(self.row(3, True)[3], "0.375")
        self.assertEqual(self.row(8, True)[3], "1.000")
        self.assertEqual(self.row(13, True)[3], "1.625")
        self.assertEqual(self.row(3)[5], 0xf800)
        self.assertEqual(self.row(8)[5], 0x0b95)
        self.assertEqual(self.row(13)[5], 0xf800)

    def test_failed_full_screen_fill_stops_drawing(self):
        self.fail_fill = True
        self.assertEqual(self.draw(0), 0)
        self.assertEqual(self.events, [("fill", 0, 0, 240, 284, 0xffff)])

    def test_provisional_pin_page_respects_reported_map(self):
        self.assertEqual(self.draw_pins(), 1)
        at = lambda x, y: next(event for event in self.events
                               if event[0] == "text" and
                               event[1:3] == (x, y))
        self.assertEqual(at(64, 52)[3], "CKS")
        self.assertEqual(at(16, 52)[3], "1.375")  # pin 11 -> S11
        self.assertEqual(at(144, 52)[3], "D2+")
        self.assertEqual(at(184, 52)[3], "1.250")  # pin 1 -> S10
        self.assertEqual(at(184, 196)[3], "?")  # pin 9 unverified
        self.assertEqual(at(184, 214)[3], "?")  # pin 10 unresolved
        self.assertEqual(at(144, 214)[5], 0xf800)
        self.assertEqual(at(144, 124)[5], 0x0000)  # pin 5 -> B06
        self.assertEqual(at(16, 196)[3], "2.500")  # pin 19 -> A02/S20
        self.assertEqual(at(13, 263)[3], "PINS 9-10: VERIFY")

    def test_map_has_distinct_channels_and_preserves_unknown_pin(self):
        expected = (10, 9, 8, 7, 6, 5, 4, 3, 0, 0,
                    11, 12, 13, 14, 15, 16, 17, 18, 20)
        mapped = []
        for pin, position in enumerate(expected, 1):
            self.emulator.call(self.symbols["gen2_hdmi_scan_position"],
                               r0=pin)
            actual = self.emulator.uc.reg_read(UC_ARM_REG_R0)
            self.assertEqual(actual, position, pin)
            if actual:
                mapped.append(actual)
            self.emulator.call(self.symbols["gen2_hdmi_map_confidence"],
                               r0=pin)
            self.assertEqual(self.emulator.uc.reg_read(UC_ARM_REG_R0),
                             0 if pin in (9, 10) else 1)
        self.assertEqual(len(mapped), len(set(mapped)))
        self.assertIn(20, mapped)


if __name__ == "__main__":
    unittest.main()
