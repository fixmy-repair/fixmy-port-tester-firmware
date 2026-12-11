"""Safety checks for the direct serial updater before any board transfer."""

import unittest
from unittest.mock import patch

from .flash_direct import expect_ack, flash, read_frame
from .frame import Frame, HOST_MARKER
from .transfer import build_enter_boot_frame


class FakePort:
    def __init__(self, incoming=b""):
        self.incoming = bytearray(incoming)
        self.writes = []

    def __enter__(self):
        return self

    def __exit__(self, *_):
        return False

    def read(self, count):
        chunk = bytes(self.incoming[:count])
        del self.incoming[:count]
        return chunk

    def write(self, data):
        self.writes.append(data)
        return len(data)

    def flush(self):
        pass

    def reset_input_buffer(self):
        pass


class DirectFlashTests(unittest.TestCase):
    def test_ack_must_match_command_index_and_success(self):
        good = Frame(HOST_MARKER, 4, 3, 7, 1, b"Y").encode()
        expect_ack(FakePort(b"diagnostic\r\n" + good), 3, 7, 0.1)
        for bad in (
            Frame(HOST_MARKER, 4, 3, 6, 1, b"Y").encode(),
            Frame(HOST_MARKER, 4, 3, 7, 1, b"N").encode(),
        ):
            with self.assertRaises((ValueError, RuntimeError)):
                expect_ack(FakePort(bad), 3, 7, 0.1)

    def test_still_running_application_blocks_image_write(self):
        # Only a valid application vector pair is needed for this gate test.
        image = bytes.fromhex("38e4ff1f01e00000") + bytes(1016)
        app_info = Frame(HOST_MARKER, 1, 4, 0, 0, b"YCS Tail")
        port = FakePort()
        with patch("protocol.flash_direct.query_info", side_effect=[app_info, app_info]), \
             patch("protocol.flash_direct.wait_for_boot_port", return_value="COM18"), \
             patch("protocol.flash_direct.serial.Serial", return_value=port):
            with self.assertRaisesRegex(RuntimeError, "still responds"):
                flash("COM18", image)
        self.assertEqual(port.writes, [build_enter_boot_frame().encode()])


if __name__ == "__main__":
    unittest.main()
