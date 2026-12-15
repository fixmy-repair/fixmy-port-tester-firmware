"""Exercise the linked Gen2 LCD startup through its real SPI and GPIO buses.

Peripheral status is modeled as ready. Only elapsed delay loops and page
rendering are bypassed; the LCD initialization, transport, and MMIO writes run.
"""

import struct
import subprocess
import sys
import unittest
from pathlib import Path

from emulate_probe import (
    Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_THUMB,
    UC_ARM_REG_C1_C0_2, UC_ARM_REG_FPEXC, UC_ARM_REG_LR,
    UC_ARM_REG_PC, UC_ARM_REG_R0,
)
from unicorn import UC_HOOK_MEM_WRITE
from test_app_layout_emulated import symbols


HERE = Path(__file__).resolve().parent
BUILD = HERE.parent / "build"


class LinkedLcdHardwareTests(unittest.TestCase):
    def test_full_lcd_startup_reaches_first_page(self) -> None:
        subprocess.run([sys.executable, str(HERE / "build_standalone.py")],
                       check=True, capture_output=True, text=True)
        elf = BUILD / "USBFIX-FixMY-gen2-unverified.elf"
        names = symbols(elf)
        image = (BUILD / "USBFIX-FixMY-gen2-unverified-app.bin").read_bytes()
        uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
        uc.mem_map(0, 0x40000)
        uc.mem_write(0x5000, image)
        uc.mem_map(0x1fff8000, 0x30000)
        uc.mem_map(0x40000000, 0x60000)
        uc.mem_map(0xe000e000, 0x2000)
        uc.mem_write(0x4005403c, b"\x28")  # XTAL bit 3 and PLL bit 5 ready
        uc.mem_write(0x40040046, b"\x01")  # ADC conversion complete
        uc.mem_write(0x40020014, b"\x20")  # SPI3 transmit ready
        uc.mem_write(0x40053800, b"\x01")  # PA0 released
        uc.mem_write(0x40053810, struct.pack("<H", 0x401))
        uc.reg_write(UC_ARM_REG_C1_C0_2, 0x00f00000)
        uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)

        delays = []
        commands = []
        spi_bytes = []
        pages = []

        def code(emu, address, size, user_data):
            if address == names["delay"]:
                delays.append(emu.reg_read(UC_ARM_REG_R0))
                emu.reg_write(UC_ARM_REG_PC, emu.reg_read(UC_ARM_REG_LR))
            elif address == names["gen2_lcd_command"]:
                # Arguments: bus in R0, command byte in R1. The linked
                # routine still executes; this records its actual calls.
                from unicorn.arm_const import UC_ARM_REG_R1
                commands.append(emu.reg_read(UC_ARM_REG_R1) & 0xff)
            elif address in (names["gen2_lcd_fill_rect"],
                             names["gen2_lcd_draw_text"]):
                pages.append(address)
                emu.reg_write(UC_ARM_REG_R0, 1)
                emu.reg_write(UC_ARM_REG_PC, emu.reg_read(UC_ARM_REG_LR))
            elif address == names["gen2_buzzer_prepare"]:
                emu.emu_stop()

        def writes(emu, access, address, size, value, user_data):
            if address == 0x40020000:
                spi_bytes.append(value & 0xff)

        uc.hook_add(UC_HOOK_CODE, code)
        uc.hook_add(UC_HOOK_MEM_WRITE, writes)
        uc.emu_start(names["Reset_Handler"] | 1, 0, count=4_000_000)
        self.assertEqual(delays, [10, 10, 120, 200, 10])
        self.assertEqual(commands[-4:], [0x36, 0x21, 0x11, 0x29])
        self.assertEqual(len(commands), 33)
        self.assertGreater(len(spi_bytes), len(commands))
        self.assertEqual(pages, [])


if __name__ == "__main__":
    unittest.main()
