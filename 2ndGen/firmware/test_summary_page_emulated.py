"""Check stock-ordered summary labels and state grouping in linked Thumb code."""

import struct
import subprocess
import sys
import unittest
from pathlib import Path

from emulate_probe import (
    Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_THUMB,
    UC_ARM_REG_C1_C0_2, UC_ARM_REG_FPEXC, UC_ARM_REG_LR,
    UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2,
    UC_ARM_REG_R3, UC_ARM_REG_SP, ProbeEmulator, RESULTS, STOCK_UI,
)
from test_app_layout_emulated import symbols


HERE = Path(__file__).resolve().parent
BUILD = HERE.parent / "build"
PAINTER = 0x20015000
TYPEC = 0x20016000
LIGHTNING = 0x20017000
FILL = 0x30010
TEXT = 0x30020
RETURN = 0x30000


class SummaryPageTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        subprocess.run([sys.executable, str(HERE / "build_standalone.py")],
                       check=True, capture_output=True, text=True)
        cls.image = (BUILD / "USBFIX-FixMY-gen2-unverified-app.bin").read_bytes()
        cls.names = symbols(BUILD / "USBFIX-FixMY-gen2-unverified.elf")

    def plan(self, mode: int, typec_states: bytes = bytes(20),
             lightning_states: bytes = bytes(7)) -> list[tuple]:
        uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
        uc.mem_map(0, 0x40000)
        uc.mem_write(0x5000, self.image)
        uc.mem_map(0x1fff8000, 0x30000)
        uc.mem_write(PAINTER, struct.pack("<III", FILL | 1, TEXT | 1, 0))
        uc.mem_write(TYPEC + 564, typec_states)
        uc.mem_write(LIGHTNING + 200, lightning_states)
        uc.reg_write(UC_ARM_REG_C1_C0_2, 0x00f00000)
        uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)
        uc.reg_write(UC_ARM_REG_SP, 0x2001c3f0)
        uc.reg_write(UC_ARM_REG_LR, RETURN | 1)
        uc.reg_write(UC_ARM_REG_R0, PAINTER)
        uc.reg_write(UC_ARM_REG_R1, TYPEC)
        uc.reg_write(UC_ARM_REG_R2, LIGHTNING)
        uc.reg_write(UC_ARM_REG_R3, mode)
        events = []

        def observe(emu, address, size, user_data):
            if address == RETURN:
                emu.emu_stop()
            elif address == FILL:
                emu.reg_write(UC_ARM_REG_R0, 1)
                emu.reg_write(UC_ARM_REG_PC, emu.reg_read(UC_ARM_REG_LR))
            elif address == TEXT:
                x = emu.reg_read(UC_ARM_REG_R0)
                y = emu.reg_read(UC_ARM_REG_R1)
                pointer = emu.reg_read(UC_ARM_REG_R2)
                height = emu.reg_read(UC_ARM_REG_R3)
                value = bytes(emu.mem_read(pointer, 32)).split(b"\0", 1)[0]
                events.append((x, y, value.decode("ascii"), height))
                emu.reg_write(UC_ARM_REG_R0, 1)
                emu.reg_write(UC_ARM_REG_PC, emu.reg_read(UC_ARM_REG_LR))

        uc.hook_add(UC_HOOK_CODE, observe)
        uc.emu_start(self.names["gen2_summary_page_plan"] | 1, 0,
                     count=100_000)
        self.assertEqual(uc.reg_read(UC_ARM_REG_PC), RETURN)
        self.assertEqual(uc.reg_read(UC_ARM_REG_R0), 1)
        return events

    def test_typec_lists_normal_and_fault_signal_names(self) -> None:
        states = bytearray(20)
        states[1] = 1
        states[13] = 3
        states[16] = 2  # stock accepted-open is normal
        events = self.plan(1, bytes(states))
        self.assertIn((13, 53, "18/20", 12), events)
        self.assertIn((13, 192, "02/20", 12), events)
        self.assertIn((20, 205, "R1-", 16), events)
        self.assertIn((48, 205, "SBU", 16), events)
        self.assertIn((13, 84, "R1+", 16), events)
        self.assertIn((41, 84, " V ", 16), events)
        self.assertIn((168, 72, "FAIL", 16), events)

    def test_lightning_counts_accepted_open_as_normal(self) -> None:
        states = bytearray(7)
        states[2] = 2
        states[3] = 3
        events = self.plan(2, lightning_states=bytes(states))
        self.assertIn((13, 53, "06/07", 12), events)
        self.assertIn((13, 192, "01/07", 12), events)
        self.assertIn((20, 205, "PWR", 16), events)
        self.assertIn((168, 72, "FAIL", 16), events)

    def test_ready_page_shows_no_stale_result(self) -> None:
        events = self.plan(0)
        self.assertIn((169, 72, "READY", 12), events)
        self.assertNotIn((13, 53, "20/20", 12), events)

    def test_contact_lists_match_stock_renderer(self) -> None:
        states = bytearray(20)
        states[1] = 1
        states[13] = 3
        modeled = self.plan(1, bytes(states))
        stubs = {
            0x6e4c: "border", 0x9fe0: "glyph", 0xaf90: "battery",
            0xa1cc: "bitmap", 0xa2d4: "status", 0xea88: "status_typec",
        }
        originals = {address: STOCK_UI.get(address) for address in stubs}
        STOCK_UI.update(stubs)
        try:
            stock = ProbeEmulator()
            for slot, state in enumerate(states):
                stock.uc.mem_write(RESULTS + slot * 0x20 + 0x20,
                                   bytes((state,)))
            actual = stock.call(0xa56c, r0=4, max_instructions=100_000)
        finally:
            for address, original in originals.items():
                if original is None:
                    STOCK_UI.pop(address, None)
                else:
                    STOCK_UI[address] = original
        # The local page supplies different branding and count artwork, but
        # uses the stock text and coordinates for the contact lists.
        stock_contacts = [(x, y, value) for name, x, y, value, _ in actual
                          if name == "text" and value in (
                              "R1+", "R1-", " V ", "SBU", "D-", "D+",
                              "CC2", "T2+", "T2-", "R2+", "R2-",
                              "CC1", "T1+", "T1-")]
        modeled_contacts = [(x, y, value) for x, y, value, _ in modeled
                            if value in (
                                "R1+", "R1-", " V ", "SBU", "D-", "D+",
                                "CC2", "T2+", "T2-", "R2+", "R2-",
                                "CC1", "T1+", "T1-")]
        self.assertEqual(modeled_contacts, stock_contacts)

    def test_lightning_contact_lists_match_stock_renderer(self) -> None:
        states = bytearray(7)
        states[2] = 2
        states[3] = 3
        modeled = self.plan(2, lightning_states=bytes(states))
        stubs = {
            0x6e4c: "border", 0x9fe0: "glyph", 0xaf90: "battery",
            0xa1cc: "bitmap", 0xa2d4: "status", 0xea58: "status_lightning",
        }
        originals = {address: STOCK_UI.get(address) for address in stubs}
        STOCK_UI.update(stubs)
        try:
            stock = ProbeEmulator()
            for slot, state in enumerate(states):
                stock.uc.mem_write(0x1fff8118 + slot * 0x20 + 0x20,
                                   bytes((state,)))
            actual = stock.call(0xa56c, r0=3, max_instructions=100_000)
        finally:
            for address, original in originals.items():
                if original is None:
                    STOCK_UI.pop(address, None)
                else:
                    STOCK_UI[address] = original
        labels = {"LOP", "LOn", "IDO", "PWR", "L1P", "L1n", "ID1"}
        stock_contacts = [(x, y, value) for name, x, y, value, _ in actual
                          if name == "text" and value in labels]
        modeled_contacts = [(x, y, value) for x, y, value, _ in modeled
                            if value in labels]
        self.assertEqual(modeled_contacts, stock_contacts)


if __name__ == "__main__":
    unittest.main()
