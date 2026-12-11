"""Small synthetic cases for the full-flash preference inspector."""

import unittest

from inspect_preferences import inspect, parse_sector


def record(ident: int, value: int, status: int = 0xFF) -> bytes:
    checksum = 0xFF ^ ident ^ 1 ^ value
    return bytes((status, ident, 1, checksum, value, 0xFF, 0xFF, 0xFF))


def version_record(value: bytes) -> bytes:
    assert len(value) == 7
    checksum = 0xFF ^ 7
    for byte in value:
        checksum ^= byte
    return bytes((0xFF, 0, 7, checksum)) + value + b"\xFF"


class PreferenceInspectorTests(unittest.TestCase):
    def test_active_and_retired_checksum(self) -> None:
        sector = bytearray(b"\xff" * 0x2000)
        sector[:4] = bytes.fromhex("5555aaaa")
        sector[4:12] = record(5, 1, 0xAC)
        sector[12:20] = record(5, 0)
        marker, records = parse_sector(sector, "A", 0xA000)
        self.assertEqual(marker, "active")
        self.assertEqual([r.address for r in records], [0xA004, 0xA00C])
        self.assertTrue(all(r.checksum_ok for r in records))

    def test_a_first_and_unmigrated_settings(self) -> None:
        image = bytearray(b"\xff" * 0x80000)
        image[0xA000:0xA004] = bytes.fromhex("5555aaaa")
        image[0xC000:0xC004] = bytes.fromhex("5555aaaa")
        image[0xA004:0xA00C] = record(5, 1)
        image[0xA00C:0xA014] = record(7, 3)
        image[0xC004:0xC00C] = record(5, 0)
        report = inspect(image)
        self.assertIn("ID 5 Language: 1 (0x01) from A 0xA004", report)
        self.assertIn("A-first reader masks B copies for IDs: 5", report)
        self.assertIn("Erasing A now would lose preference IDs: 7", report)

    def test_version_record_and_stale_image_version(self) -> None:
        image = bytearray(b"\xff" * 0x80000)
        image[0xA000:0xA004] = bytes.fromhex("5555aaaa")
        image[0xA004:0xA010] = version_record(b"0101042")
        image[0xC000:0xC004] = bytes.fromhex("5555aaaa")
        image[0xC004:0xC010] = version_record(b"0101043")
        report = inspect(image)
        self.assertIn("ID 0 Version: '0101042' from A 0xA004", report)
        self.assertIn("Version differs from image: 0101043", report)
        self.assertIn("A-first reader masks B copies for IDs: 0", report)
        self.assertNotIn("Checksum anomalies", report)


if __name__ == "__main__":
    unittest.main()
