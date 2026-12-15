"""Checks against stock updater image and observed second-generation replies."""

import unittest

from ota_protocol import (
    CMD_TEST,
    CMD_UPDATE_HANDSHAKE,
    CMD_UPDATE_REBOOT,
    CMD_UPDATE_RESET,
    IMAGE_DESCRIPTOR,
    STOCK_IMAGE,
    image_crc32,
    packet,
    parse_packets,
    staged_image_crc16,
)
from package_image import MAX_APP_SIZE, make_image
from ota_plan import F3, F4, packet_plan


class OtaProtocolTests(unittest.TestCase):
    def test_stock_descriptor(self) -> None:
        image = STOCK_IMAGE.read_bytes()
        kind, version, hardware, reserved, size, crc, checksum = (
            IMAGE_DESCRIPTOR.unpack(image[-16:])
        )
        self.assertEqual((kind, version, hardware, reserved), (21, 46, 0, 0))
        self.assertEqual(size, len(image) - 16)
        self.assertEqual(crc, image_crc32(image[:-16]))
        self.assertEqual(checksum, sum(image[:-16]) & 0xFFFFFFFF)
        self.assertEqual(make_image(image[:-16], version=46), image)
        self.assertEqual(staged_image_crc16(image[:-16]), 0x9DE5)

    def test_observed_packets(self) -> None:
        self.assertEqual(packet(CMD_TEST), bytes.fromhex("a5 e1 00 00 d6 ad"))
        self.assertEqual(packet(CMD_UPDATE_RESET, 0x5A), bytes.fromhex("a5 f0 5a 00 5d 83"))
        self.assertEqual(packet(CMD_UPDATE_HANDSHAKE), bytes.fromhex("a5 f1 00 00 f6 7e"))
        self.assertEqual(packet(CMD_UPDATE_REBOOT, 0xA5), bytes.fromhex("a5 f5 a5 00 54 7c"))
        self.assertEqual(
            parse_packets(bytes.fromhex("00 a5 f1 80 00 1a 72 ff")),
            [(CMD_UPDATE_HANDSHAKE, 0x80, b"")],
        )

    def test_rejects_payload_crossing_staging_boundary(self) -> None:
        stock_payload = STOCK_IMAGE.read_bytes()[:-16]
        oversized = stock_payload + bytes(MAX_APP_SIZE + 1 - len(stock_payload))
        with self.assertRaisesRegex(ValueError, "staging boundary"):
            make_image(oversized, version=47)

    def test_stock_packet_plan_round_trip(self) -> None:
        image = STOCK_IMAGE.read_bytes()
        frames = packet_plan(image)
        self.assertEqual(frames[0], packet(CMD_UPDATE_RESET, 0x5A))
        self.assertEqual(frames[2], packet(0xF2, 0x5A, image[-16:]))
        self.assertEqual(frames[-1], packet(CMD_UPDATE_REBOOT, 0xA5))
        self.assertEqual(sum(frame[1] == F3 for frame in frames), 332)
        self.assertEqual(frames[-2][1], F4)
        self.assertEqual(frames[-2][3], 4)
        self.assertEqual(
            b"".join(frame[4:-2] for frame in frames[3:-1]), image[:-16]
        )


if __name__ == "__main__":
    unittest.main()
