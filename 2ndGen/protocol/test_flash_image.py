"""Check updater acknowledgement gates without touching a serial port."""

import unittest

from flash_image import ACK_OK, flash, read_ack
from ota_plan import F4, F5
from ota_protocol import CMD_TEST, STOCK_IMAGE, packet


class FakeLink:
    def __init__(self, reject_f4: bool = False) -> None:
        self.reject_f4 = reject_f4
        self.written: list[bytes] = []
        self.reply = bytearray()

    def write(self, data: bytes) -> int:
        self.written.append(data)
        command = data[1]
        status = 0 if command == CMD_TEST else ACK_OK[command]
        if self.reject_f4 and command == F4:
            status = 0xE7
        self.reply.extend(packet(command, status))
        return len(data)

    def read(self, count: int) -> bytes:
        if not self.reply:
            return b""
        result = bytes(self.reply[:count])
        del self.reply[:count]
        return result


class FlashImageTests(unittest.TestCase):
    def test_no_commit_after_final_checksum_error(self) -> None:
        link = FakeLink(reject_f4=True)
        with self.assertRaisesRegex(RuntimeError, "status 0xE7"):
            flash(link, STOCK_IMAGE.read_bytes())
        commands = [frame[1] for frame in link.written]
        self.assertIn(F4, commands)
        self.assertNotIn(F5, commands)

    def test_success_requires_distinct_descriptor_ack(self) -> None:
        link = FakeLink()
        flash(link, STOCK_IMAGE.read_bytes())
        commands = [frame[1] for frame in link.written]
        self.assertEqual(commands[0], CMD_TEST)
        self.assertEqual(commands[-1], F5)
        self.assertEqual(commands.count(F5), 1)

    def test_ack_parser_ignores_noise_and_bad_crc(self) -> None:
        link = FakeLink()
        broken = bytearray(packet(F4, 0x80))
        broken[-1] ^= 1
        link.reply.extend(b"noise" + broken + packet(F4, 0x80))
        self.assertEqual(read_ack(link, F4, 0.2), 0x80)

    def test_ack_parser_recovers_start_inside_damaged_frame(self) -> None:
        link = FakeLink()
        # A bogus length would otherwise swallow the beginning of the ACK.
        link.reply.extend(bytes((0xA5, 0xF4, 0, 7)) + packet(F4, 0x80))
        self.assertEqual(read_ack(link, F4, 0.2), 0x80)


if __name__ == "__main__":
    unittest.main()
