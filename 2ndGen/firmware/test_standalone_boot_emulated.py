"""Smoke-test the linked second-generation image through peripheral setup.

The LCD controller is stubbed because its full pixel stream and hardware
delays are tested separately. Clock, GPIO, ADC, USART and TIMER4 setup run
against mapped MMIO so a setup failure cannot silently pass this check.
"""

import re
import struct
import subprocess
import sys
import unittest
from pathlib import Path

from emulate_probe import (
    Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_THUMB,
    UC_ARM_REG_C1_C0_2, UC_ARM_REG_FPEXC, UC_ARM_REG_LR,
    UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_SP,
)
from unicorn import UC_HOOK_MEM_WRITE
from test_app_layout_emulated import symbols


HERE = Path(__file__).resolve().parent
BUILD = HERE.parent / "build"


class StandaloneBootTests(unittest.TestCase):
    def test_lcd_failure_keeps_serial_recovery_available(self) -> None:
        subprocess.run([sys.executable, str(HERE / "build_standalone.py")],
                       check=True, capture_output=True, text=True)
        elf = BUILD / "USBFIX-FixMY-gen2-unverified.elf"
        names = symbols(elf)
        image = (BUILD / "USBFIX-FixMY-gen2-unverified-app.bin").read_bytes()
        disassembly = subprocess.check_output(
            ["arm-none-eabi-objdump", "-d", str(elf)], text=True)
        waits = [int(match.group(1), 16) for match in
                 re.finditer(r"(?m)^\s*([0-9a-f]+):\s+[0-9a-f]+\s+wfi\s*$",
                             disassembly)]
        self.assertEqual(len(waits), 3)
        uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
        uc.mem_map(0, 0x40000)
        uc.mem_write(0x5000, image)
        uc.mem_map(0x1fff8000, 0x30000)
        uc.mem_map(0x40000000, 0x60000)
        uc.mem_map(0xe000e000, 0x2000)
        uc.mem_write(0x4005403c, b"\x28")
        uc.mem_write(0x40040046, b"\x01")
        uc.reg_write(UC_ARM_REG_C1_C0_2, 0x00f00000)
        uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)
        reached = []
        irq_returns = []
        sent = bytearray()

        def observe(emu, address, size, user_data):
            if address == names["gen2_lcd_hardware_initialize"]:
                emu.reg_write(UC_ARM_REG_R0, 0)
                emu.reg_write(UC_ARM_REG_PC, emu.reg_read(UC_ARM_REG_LR))
            elif address == waits[0]:
                reached.append(address)
                emu.emu_stop()
            elif address == 0x30000:
                irq_returns.append(address)
                emu.emu_stop()

        def capture_uart_write(emu, access, address, size, value, user_data):
            if address == 0x40021004:
                sent.append(value & 0xff)

        uc.hook_add(UC_HOOK_CODE, observe)
        uc.hook_add(UC_HOOK_MEM_WRITE, capture_uart_write)
        uc.emu_start(names["Reset_Handler"] | 1, 0, count=2_000_000)
        self.assertEqual(reached, [waits[0]])
        self.assertEqual(struct.unpack("<I", uc.mem_read(0xe000e100, 4))[0]
                         & 2, 2)
        self.assertEqual(struct.unpack("<I", uc.mem_read(0x4002100c, 4))[0]
                         & 0x20, 0x20)
        ping = bytes.fromhex("a5 e1 00 00 d6 ad")
        for byte in ping:
            uc.mem_write(0x40021000, struct.pack("<I", 0x60))
            uc.mem_write(0x40021004, struct.pack("<I", byte << 16))
            uc.reg_write(UC_ARM_REG_LR, 0x30001)
            uc.emu_start(names["USART3_IRQHandler"] | 1, 0,
                         count=100_000)
        self.assertEqual(len(irq_returns), len(ping))
        self.assertEqual(sent, ping)

    def test_reaches_idle_loop_after_peripheral_setup(self) -> None:
        subprocess.run([sys.executable, str(HERE / "build_standalone.py")],
                       check=True, capture_output=True, text=True)
        elf = BUILD / "USBFIX-FixMY-gen2-unverified.elf"
        image = (BUILD / "USBFIX-FixMY-gen2-unverified-app.bin").read_bytes()
        names = symbols(elf)
        disassembly = subprocess.check_output(
            ["arm-none-eabi-objdump", "-d", str(elf)], text=True)
        waits = [int(match.group(1), 16) for match in
                 re.finditer(r"(?m)^\s*([0-9a-f]+):\s+[0-9a-f]+\s+wfi\s*$",
                             disassembly)]
        self.assertEqual(len(waits), 3)
        loop_wait = waits[-1]
        uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
        uc.mem_map(0, 0x40000)
        uc.mem_write(0x5000, image)
        uc.mem_map(0x1fff8000, 0x30000)
        uc.mem_map(0x40000000, 0x60000)
        uc.mem_map(0xe000e000, 0x2000)
        uc.mem_write(0x4005403c, b"\x28")  # XTAL bit 3 and PLL bit 5 ready
        uc.mem_write(0x40040046, b"\x01")  # ADC conversion complete
        uc.mem_write(0x40053800, b"\x01")  # released PA0 button
        uc.mem_write(0x40053810, struct.pack("<H", 0x401))  # PB0/PB10 high
        uc.mem_write(0x4004005a, struct.pack("<H", 2300))  # ADC channel 5
        uc.reg_write(UC_ARM_REG_C1_C0_2, 0x00f00000)
        uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)
        uc.reg_write(UC_ARM_REG_SP, 0)
        reached = []
        typec_pages = []
        hdmi_pages = []
        summary_pages = []
        raw_hdmi_pages = []
        lightning_pages = []
        irq_returns = []
        stubbed = {
            names["gen2_lcd_hardware_initialize"],
            names["gen2_lcd_fill_rect"],
            names["gen2_lcd_draw_text"],
        }

        def observe(emu, address, size, user_data):
            if address in stubbed:
                emu.reg_write(UC_ARM_REG_R0, 1)
                emu.reg_write(UC_ARM_REG_PC, emu.reg_read(UC_ARM_REG_LR))
            elif address == loop_wait:
                reached.append(address)
                emu.emu_stop()
            elif address == names["gen2_type_c_page_draw"]:
                typec_pages.append(address)
            elif address == names["gen2_hdmi_pin_page_draw"]:
                hdmi_pages.append(address)
            elif address == names["gen2_hdmi_page_draw"]:
                raw_hdmi_pages.append(address)
            elif address == names["gen2_summary_page_draw"]:
                summary_pages.append(address)
            elif address == names["gen2_lightning_page_draw"]:
                lightning_pages.append(address)
            elif address == 0x30000:
                irq_returns.append(address)
                emu.emu_stop()

        uc.hook_add(UC_HOOK_CODE, observe)
        uc.emu_start(names["Reset_Handler"] | 1, 0,
                     count=2_000_000)
        self.assertEqual(reached, [loop_wait])
        self.assertEqual(summary_pages,
                         [names["gen2_summary_page_draw"]])
        self.assertEqual(struct.unpack("<I", uc.mem_read(0xe000ed08, 4))[0],
                         0x5000)
        self.assertEqual(struct.unpack("<I", uc.mem_read(0xe000ed88, 4))[0]
                         & 0x00f00000, 0x00f00000)
        self.assertEqual(uc.mem_read(0x40054026, 1)[0] & 7, 5)
        self.assertEqual(struct.unpack("<I", uc.mem_read(0x4005105c, 4))[0]
                         & 0x1ff, 0x146)
        self.assertEqual(struct.unpack("<I", uc.mem_read(0x40051060, 4))[0],
                         289)
        self.assertEqual(struct.unpack("<I", uc.mem_read(0x40051074, 4))[0],
                         0x106)
        self.assertEqual(struct.unpack("<I", uc.mem_read(0x40015804, 4))[0],
                         0x20d)
        self.assertEqual(struct.unpack("<I", uc.mem_read(0x40015880, 4))[0],
                         0x1033)
        self.assertEqual(struct.unpack("<I", uc.mem_read(0x5000 + 22 * 4,
                                                        4))[0],
                         names["TIMERA_IRQHandler"] | 1)
        # ISER is set-only hardware, while ordinary emulator RAM preserves
        # only the final write. Timer setup writes IRQ0 last; the USART RX
        # enable is checked in its own control register.
        self.assertEqual(struct.unpack("<I", uc.mem_read(0xe000e100, 4))[0]
                         & 1, 1)
        self.assertEqual(struct.unpack("<I", uc.mem_read(0x4002100c, 4))[0]
                         & 0x20, 0x20)

        # Advance the application scheduler through its first two selector
        # deadlines. The first selects channel 1; the second stores its ADC
        # value and should trigger the automatic Type-C test request.
        scheduler = names["app_scheduler"]
        for tick, expected_position in ((50, 1), (100, 2)):
            uc.mem_write(names["app_tick"], struct.pack("<I", tick))
            uc.mem_write(0x40040046, b"\x01")
            for channel in range(2, 8):
                uc.mem_write(0x40040050 + 2 * channel,
                             struct.pack("<H", 4095 if channel == 7 else
                                         1200 if channel == 6 else
                                         2300 if channel == 5 else 0))
            uc.emu_start((loop_wait + 2) | 1, 0, count=300_000)
            self.assertEqual(uc.mem_read(scheduler + 8, 1)[0],
                             expected_position)
        first_result = struct.unpack("<f", uc.mem_read(
            scheduler + 36 + 10 * 4, 4))[0]
        self.assertAlmostEqual(first_result, 1200 * 3.305 / 4096,
                               places=3)
        self.assertEqual(uc.mem_read(names["app_typec"] + 1, 1)[0], 1)
        self.assertEqual(uc.mem_read(names["app_buzzer"], 1)[0], 1)
        self.assertEqual(struct.unpack("<I", uc.mem_read(
            names["app_buzzer"] + 4, 4))[0], 400)

        tone_writes = []

        def capture_tone(emu, access, address, size, value, user_data):
            if address in (0x40053818, 0x4005381a) and value & 0x10:
                tone_writes.append(address)

        tone_hook = uc.hook_add(UC_HOOK_MEM_WRITE, capture_tone)
        for _ in range(10):
            uc.reg_write(UC_ARM_REG_LR, 0x30001)
            uc.emu_start(names["TIMERA_IRQHandler"] | 1, 0,
                         count=100_000)
        uc.hook_del(tone_hook)
        self.assertEqual(tone_writes,
                         [0x40053818] + [0x4005381a] * 9 +
                         [0x40053818])
        self.assertEqual(struct.unpack("<H", uc.mem_read(
            names["app_buzzer"] + 2, 2))[0], 0)
        irq_returns.clear()

        # Five complete sweeps collect samples; the sixth finalizes them
        # and renders the Type-C result. Keep Lightning's ADC channel open
        # so its independent insertion path does not interrupt this check.
        for tick in range(150, 6051, 50):
            uc.mem_write(names["app_tick"], struct.pack("<I", tick))
            uc.mem_write(0x40040046, b"\x01")
            uc.emu_start((loop_wait + 2) | 1, 0, count=300_000)
        self.assertEqual(uc.mem_read(names["app_typec"] + 1, 1)[0], 0)
        self.assertEqual(uc.mem_read(names["app_buzzer"], 1)[0], 0)
        self.assertEqual(uc.mem_read(names["app_battery"] + 8, 1)[0], 2)
        self.assertEqual(typec_pages, [names["gen2_type_c_page_draw"]])
        saved = struct.unpack("<f", uc.mem_read(
            names["app_typec"] + 484 + 10 * 4, 4))[0]
        self.assertAlmostEqual(saved, first_result, places=3)

        # A PA1 long press on a Type-C result selects the dedicated HDMI
        # pin page without replacing the completed diode readings.
        key1 = names["app_keys"] + 14
        uc.mem_write(key1 + 4, b"\x03\x02")  # state 3, event 2
        uc.mem_write(names["app_tick"], struct.pack("<I", 6100))
        uc.mem_write(0x40040046, b"\x01")
        uc.emu_start((loop_wait + 2) | 1, 0, count=300_000)
        self.assertEqual(hdmi_pages, [names["gen2_hdmi_pin_page_draw"]])
        self.assertAlmostEqual(struct.unpack("<f", uc.mem_read(
            names["app_typec"] + 484 + 10 * 4, 4))[0], saved,
            places=3)

        # A short PA1 press retests the current connection and returns to
        # HDMI instead of silently reverting to the Type-C layout.
        uc.mem_write(key1 + 4, b"\x00\x01")  # state 0, event 1
        for tick in range(6150, 12101, 50):
            uc.mem_write(names["app_tick"], struct.pack("<I", tick))
            uc.mem_write(0x40040046, b"\x01")
            uc.emu_start((loop_wait + 2) | 1, 0, count=300_000)
        self.assertEqual(uc.mem_read(names["app_typec"] + 1, 1)[0], 0)
        self.assertEqual(hdmi_pages,
                         [names["gen2_hdmi_pin_page_draw"]] * 2)
        self.assertEqual(typec_pages, [names["gen2_type_c_page_draw"]])

        # Once the connected port is removed, fresh scan positions go open
        # while the completed HDMI result and its page remain visible.
        uc.mem_write(0x4004005c, struct.pack("<H", 4095))
        for tick in range(12150, 13101, 50):
            uc.mem_write(names["app_tick"], struct.pack("<I", tick))
            uc.mem_write(0x40040046, b"\x01")
            uc.emu_start((loop_wait + 2) | 1, 0, count=300_000)
        self.assertEqual(uc.mem_read(names["app_presence"] + 1, 1)[0], 0)
        self.assertEqual(hdmi_pages,
                         [names["gen2_hdmi_pin_page_draw"]] * 2)
        self.assertAlmostEqual(struct.unpack("<f", uc.mem_read(
            names["app_typec"] + 484 + 10 * 4, 4))[0], saved,
            places=3)

        # The custom cycle returns to the stock page-1 summary, where a
        # further long press restores the latest Type-C result.
        for tick in (13150, 13200, 13250):
            uc.mem_write(key1 + 4, b"\x03\x02")
            uc.mem_write(names["app_tick"], struct.pack("<I", tick))
            uc.mem_write(0x40040046, b"\x01")
            uc.emu_start((loop_wait + 2) | 1, 0, count=300_000)
        self.assertEqual(raw_hdmi_pages,
                         [names["gen2_hdmi_page_draw"]])
        self.assertEqual(summary_pages,
                         [names["gen2_summary_page_draw"]] * 2)
        self.assertEqual(typec_pages,
                         [names["gen2_type_c_page_draw"]] * 2)

        # A manual PB0 Lightning test follows the separate seven-channel
        # collection path, then key 2 long press toggles its summary page.
        key2 = names["app_keys"] + 28
        uc.mem_write(key2 + 4, b"\x00\x01")
        for tick in range(13300, 20301, 50):
            uc.mem_write(names["app_tick"], struct.pack("<I", tick))
            uc.mem_write(0x40040046, b"\x01")
            uc.emu_start((loop_wait + 2) | 1, 0, count=300_000)
            if lightning_pages:
                break
        self.assertEqual(lightning_pages,
                         [names["gen2_lightning_page_draw"]])
        self.assertEqual(uc.mem_read(names["app_lightning"] + 1, 1)[0], 0)
        for tick in (20400, 20450):
            uc.mem_write(key2 + 4, b"\x03\x02")
            uc.mem_write(names["app_tick"], struct.pack("<I", tick))
            uc.mem_write(0x40040046, b"\x01")
            uc.emu_start((loop_wait + 2) | 1, 0, count=300_000)
        self.assertEqual(summary_pages,
                         [names["gen2_summary_page_draw"]] * 3)
        self.assertEqual(lightning_pages,
                         [names["gen2_lightning_page_draw"]] * 2)

        # The linked USART IRQ must reach the application-side E1 echo
        # runtime, with no updater command or flash operation involved.
        sent = bytearray()

        def capture_uart_write(emu, access, address, size, value, user_data):
            if address == 0x40021004:
                sent.append(value & 0xff)

        uc.hook_add(UC_HOOK_MEM_WRITE, capture_uart_write)
        ping = bytes.fromhex("a5 e1 00 00 d6 ad")
        for byte in ping:
            uc.mem_write(0x40021000, struct.pack("<I", 0x60))
            uc.mem_write(0x40021004, struct.pack("<I", byte << 16))
            uc.reg_write(UC_ARM_REG_LR, 0x30001)
            uc.emu_start(names["USART3_IRQHandler"] | 1, 0,
                         count=100_000)
        self.assertEqual(len(irq_returns), len(ping))
        self.assertEqual(sent, ping)


if __name__ == "__main__":
    unittest.main()
