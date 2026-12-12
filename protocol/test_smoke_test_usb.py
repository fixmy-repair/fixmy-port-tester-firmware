"""Check the loaded monitor acceptance gate with captured frame values."""

import unittest

from .frame import Frame, DEVICE_MARKER
from .smoke_test_usb import check_monitor_frames, identify


def sample(voltage_mv: int, current_100ua: int) -> Frame:
    payload = current_100ua.to_bytes(4, "big") + voltage_mv.to_bytes(4, "big")
    return Frame(DEVICE_MARKER, 4, 5, 0, 0, payload)


class MonitorAcceptanceTests(unittest.TestCase):
    def test_original_and_live_brand_identities(self):
        payload = bytearray(92)
        payload[0x18:0x1C] = b"Tail"
        payload[0x30:0x35] = b"Y10.0"
        payload[0x38:0x3F] = b"0101043"
        payload[0x40:0x42] = b"24"
        payload[0x44:0x5C] = b"0123456789ABCDEF01234567"
        for brand, model in ((b"YCS", b"Y10.0"),
                             (b"Qianli", b"Q10.0")):
            payload[:0x18] = brand.ljust(0x18, b"\0")
            payload[0x30:0x38] = model.ljust(8, b"\0")
            self.assertEqual(identify(bytes(payload))["version"], "0101043")

    def test_loaded_readings_match_screen_with_small_jitter(self):
        frames = [sample(4948, 1700), sample(4954, 1740), sample(4951, 1720)]
        self.assertEqual(check_monitor_frames(frames, 4.951, 0.172, 0.01, 0.005),
                         (3, 4.951, 0.172))

    def test_zero_scale_is_rejected_even_when_frames_arrive(self):
        frames = [sample(0, 0), sample(0, 0), sample(0, 0)]
        with self.assertRaisesRegex(ValueError, "voltage"):
            check_monitor_frames(frames, 4.951, 0.172)

    def test_missing_or_wrong_length_samples_are_rejected(self):
        frame = Frame(DEVICE_MARKER, 4, 5, 0, 0, b"\0")
        with self.assertRaisesRegex(ValueError, "No valid"):
            check_monitor_frames([frame])


if __name__ == "__main__":
    unittest.main()
