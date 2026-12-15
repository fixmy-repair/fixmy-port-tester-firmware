"""Exercise compiled diagnostic control flow without second-generation hardware."""

import struct
import sys
import unittest
from pathlib import Path

from emulate_probe import (
    ADC_RECORD, ProbeEmulator, RESULTS, UC_ARM_REG_R0, UC_ARM_REG_S0,
)
from build_probe import BUILD

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "protocol"))
from ota_protocol import STOCK_IMAGE, staged_image_crc16


class ProbeEmulationTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        cls.emulator = ProbeEmulator()

    def test_page_toggle_and_retest_state(self) -> None:
        emulator = self.emulator
        emulator.page_state = 3
        events = emulator.call("hdmi_key1_event", r0=1)
        self.assertEqual(emulator.page_state, 0x83)
        self.assertEqual(events[0][0], "show_page")
        self.assertEqual(events[0][1], 3)
        self.assertIn("HDMI PROBE", [event[3] for event in events
                                     if event[0] == "text"])

        emulator.call("store_page_state", r4=2)
        self.assertEqual(emulator.page_state, 0x82)
        emulator.call("store_page_state", r4=3)
        self.assertEqual(emulator.page_state, 0x83)

        emulator.call("hdmi_key1_event", r0=1)
        self.assertEqual(emulator.page_state, 0xC3)
        self.assertIn("HDMI RAW", [event[3] for event in
                                   emulator.call("draw_type_c_or_hdmi")
                                   if event[0] == "text"])
        emulator.call("store_page_state", r4=2)
        self.assertEqual(emulator.page_state, 0xC2)
        emulator.call("store_page_state", r4=3)
        self.assertEqual(emulator.page_state, 0xC3)

        emulator.call("hdmi_key1_event", r0=1)
        self.assertEqual(emulator.page_state, 3)
        self.assertEqual(emulator.call("draw_type_c_or_hdmi")[0][0], "type_c")

    def test_twenty_scan_rows_and_stock_result_states(self) -> None:
        emulator = self.emulator
        emulator.page_state = 0x83
        for position in range(1, 21):
            emulator.set_result(position, 0, 0.840)
        emulator.set_result(1, 3, 0.070)
        emulator.set_result(2, 1, 3.300)
        emulator.set_result(3, 2, 3.300)
        emulator.set_result(4, 0, 0.848)

        events = emulator.call("draw_type_c_or_hdmi")
        labels = [event[3] for event in events if event[0] == "text"]
        self.assertEqual([f"S{position:02d}" for position in range(1, 21)],
                         sorted((label for label in labels
                                 if len(label) == 3 and label.startswith("S"))))
        self.assertIn(("text", 39, 52, "GND", 0xF800), events)
        self.assertIn(("text", 39, 70, "OL", 0xF800), events)
        self.assertIn(("text", 39, 88, "OL", 0x0B95), events)
        number = next(event for event in events if event[0] == "number" and event[2] == 106)
        self.assertEqual(number[1], 39)
        self.assertAlmostEqual(number[3], 0.848, places=3)
        self.assertEqual(number[4], 0x0B95)

        emulator.page_state = 0xC3
        raw = emulator.call("draw_type_c_or_hdmi")
        numbers = [event for event in raw if event[0] == "number"]
        self.assertEqual(len(numbers), 20)
        self.assertAlmostEqual(next(event for event in numbers
                                    if event[1:3] == (39, 52))[3], 0.070,
                               places=3)
        self.assertAlmostEqual(next(event for event in numbers
                                    if event[1:3] == (39, 70))[3], 3.300,
                               places=3)
        self.assertIn(("text", 7, 52, "S01", 0xF800), raw)
        self.assertIn(("text", 7, 70, "S02", 0xF800), raw)

    def test_stock_scanner_selects_twenty_distinct_channels(self) -> None:
        emulator = self.emulator
        emulator.scan_position = 0
        observed = []
        for position in range(1, 21):
            events = emulator.call(0x10B60)
            self.assertEqual(emulator.scan_position, position)
            self.assertEqual(events[0][0:2], ("store_sample", position - 1))
            selectors = [(event[0], event[1], event[2]) for event in events[1:]]
            self.assertEqual(len(selectors), 6)
            observed.append(tuple(selectors))

            address = (position - 1) % 8 if position <= 8 else (
                position - 9 if position <= 12 else position - 13)
            expected = [
                ("selector_s" if position <= 8 else "selector_r", 0, 0x100),
                ("selector_s" if 9 <= position <= 12 else "selector_r", 1, 0x8000),
                ("selector_s" if position >= 13 else "selector_r", 1, 0x4000),
            ]
            for bit, mask in ((0, 0x2000), (1, 0x4000), (2, 0x8000)):
                expected.append(("selector_r" if address & (1 << bit)
                                 else "selector_s", 2, mask))
            self.assertEqual(selectors, expected)
        self.assertEqual(len(set(observed)), 20)
        events = emulator.call(0x10B60)
        self.assertEqual(events[0][0:2], ("store_sample", 20))
        self.assertEqual(emulator.scan_position, 1)

    def test_stock_store_routes_adc_values_to_each_result_slot(self) -> None:
        emulator = self.emulator
        emulator.set_adc_record(primary=1.5, offset_a=0.2, offset_b=0.3,
                                lightning=0.77)
        for position in range(1, 21):
            emulator.call(0x110C4, r0=position, execute_store=True)
            expected = 1.5 if position <= 8 else (
                1.2 if position <= 12 else 1.3)
            self.assertAlmostEqual(emulator.read_latest_sample(position),
                                   expected, places=5)

    def test_stock_insertion_check_accepts_any_of_twenty_channels(self) -> None:
        emulator = self.emulator
        for slot in range(20):
            emulator.uc.mem_write(RESULTS + slot * 0x20 + 4,
                                  struct.pack("<f", 3.3))
        emulator.call(0xEA88)
        self.assertEqual(emulator.uc.reg_read(UC_ARM_REG_R0), 0)
        for slot in range(20):
            address = RESULTS + slot * 0x20 + 4
            emulator.uc.mem_write(address, struct.pack("<f", 0.1))
            emulator.call(0xEA88)
            self.assertEqual(emulator.uc.reg_read(UC_ARM_REG_R0), 1,
                             f"stock insertion check missed slot {slot}")
            emulator.uc.mem_write(address, struct.pack("<f", 3.3))

    def test_stock_classifier_voltage_and_stability_boundaries(self) -> None:
        emulator = self.emulator
        samples_address = 0x20010000
        cases = (
            ((0.07,) * 5, 0.07, 3),
            ((0.08,) * 5, 0.08, 3),
            ((0.84,) * 5, 0.84, 0),
            ((2.99,) * 5, 2.99, 0),
            ((3.0,) * 5, 3.0, 1),
            ((0.5,) * 4 + (0.9,), 0.58, 0),
            ((0.5,) * 4 + (1.1,), 0.62, 1),
        )
        for samples, average, expected in cases:
            emulator.uc.mem_write(samples_address,
                                  b"".join(struct.pack("<f", value)
                                           for value in samples))
            emulator.uc.reg_write(
                UC_ARM_REG_S0,
                struct.unpack("<I", struct.pack("<f", average))[0],
            )
            emulator.call(0xE54C, r0=samples_address)
            self.assertEqual(emulator.uc.reg_read(UC_ARM_REG_R0), expected,
                             (samples, average))

    def test_stock_adc_scales_six_conversion_channels(self) -> None:
        emulator = self.emulator
        counts = (0, 100, 512, 1024, 2048, 4095)
        emulator.adc_counts = counts
        try:
            events = emulator.call(0x5FB8)
        finally:
            emulator.adc_counts = None
        self.assertIn(("adc_scan", 0x1FFF8520, 6), events)
        for channel, count in enumerate(counts):
            value = struct.unpack(
                "<f", emulator.uc.mem_read(ADC_RECORD + channel * 4, 4)
            )[0]
            self.assertAlmostEqual(value, count * 3.305 / 4096,
                                   places=5, msg=f"ADC channel {channel}")

    def test_stock_finalizer_feeds_all_four_probe_states(self) -> None:
        emulator = self.emulator
        voltage_by_slot = {0: 3.3, 4: 3.3, 5: 0.07}
        emulator.uc.mem_write(RESULTS, bytes((0, 1)))
        for slot in range(20):
            value = voltage_by_slot.get(slot, 0.84)
            emulator.uc.mem_write(RESULTS + slot * 0x20 + 4,
                                  struct.pack("<f", value))
        for _ in range(6):
            emulator.call(0x10294, r0=RESULTS, execute_finalize=True)
        self.assertEqual(list(emulator.uc.mem_read(RESULTS, 2)), [0, 0])
        for slot, state in ((0, 2), (4, 1), (5, 3), (6, 0)):
            actual = emulator.uc.mem_read(RESULTS + slot * 0x20 + 0x20, 1)[0]
            self.assertEqual(actual, state, f"stock result slot {slot}")

        emulator.page_state = 0x83
        events = emulator.call("draw_type_c_or_hdmi")
        self.assertIn(("text", 157, 52, "OL", 0x0B95), events)  # S11
        self.assertIn(("text", 157, 124, "OL", 0xF800), events)  # S15
        self.assertIn(("text", 157, 142, "GND", 0xF800), events)  # S16
        number = next(event for event in events
                      if event[0] == "number" and event[1:3] == (157, 160))
        self.assertAlmostEqual(number[3], 0.84, places=3)  # S17

    def test_staged_crc16_matches_stock_code_for_both_images(self) -> None:
        emulator = self.emulator
        candidate = BUILD / "USBFIX-HDMI-probe-v0.4.7-unverified.bin"
        for image in (STOCK_IMAGE, candidate):
            payload = image.read_bytes()[:-16]
            emulator.uc.mem_write(0x28000, payload)
            emulator.call(0xE648, r0=0x28000, r1=len(payload) & 0xFFFF,
                          r2=0x7C)
            actual = emulator.uc.reg_read(UC_ARM_REG_R0) & 0xFFFF
            self.assertEqual(actual, staged_image_crc16(payload), image.name)

    def test_stock_startup_initializes_boot_record_to_zero(self) -> None:
        emulator = self.emulator
        emulator.uc.mem_write(0x1FFF8510, bytes([0xA5]) * 8)
        emulator.call(0x59EE, r0=0x152C8, r1=0x1FFF8000, r2=0x520)
        self.assertEqual(bytes(emulator.uc.mem_read(0x1FFF8510, 8)), bytes(8))


if __name__ == "__main__":
    unittest.main()
