"""Offline safety and session tests for the direct SWD backup path."""

import struct
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

import backup_flash_swd as backup


class FakeAP:
    def __init__(self, image):
        self.image = image
        self.address = 0
        self.reads = []

    def read_memory_block8(self, address, size):
        self.reads.append((address, size))
        return list(self.image[address:address + size])


class FakeSession:
    def __init__(self, ap):
        self.board = type("Board", (), {})()
        self.board.target = type("Target", (), {})()
        self.board.target.aps = {0: ap}
        self.entered = False
        self.exited = False

    def __enter__(self):
        self.entered = True
        return self

    def __exit__(self, *_):
        self.exited = True


class BackupTests(unittest.TestCase):
    def test_direct_reads_use_safe_options_and_two_sessions(self):
        image = bytes(range(256)) * 32
        sessions = []
        options = []

        def choose(**kwargs):
            options.append(kwargs)
            session = FakeSession(FakeAP(image))
            sessions.append(session)
            return session

        with patch.object(backup, "MEM_AP", FakeAP), \
             patch.object(backup, "FLASH_BYTES", len(image)), \
             patch.object(backup.ConnectHelper, "session_with_chosen_probe", choose):
            self.assertEqual(backup.read_once(None), image)
            self.assertEqual(backup.read_once(None), image)

        self.assertEqual(len(sessions), 2)
        self.assertTrue(all(s.entered and s.exited for s in sessions))
        self.assertTrue(all(s.board.target.aps[0].reads ==
                            [(0, 4096), (4096, 4096)] for s in sessions))
        for call in options:
            self.assertFalse(call["blocking"])
            settings = call["options"]
            self.assertEqual(settings["target_override"], "hc32f460xe")
            self.assertIs(settings["auto_unlock"], False)
            self.assertIs(settings["no_config"], True)
            self.assertEqual(settings["connect_mode"], "halt")
            self.assertIs(settings["resume_on_disconnect"], True)
            self.assertIs(settings["cache.enable_memory"], False)
            self.assertEqual(settings["user_script"], str(backup.USER_SCRIPT))

    def test_no_probe_stops_without_making_backup_files(self):
        with patch.object(backup.ConnectHelper, "session_with_chosen_probe", return_value=None):
            with self.assertRaisesRegex(RuntimeError, "No matching SWD"):
                backup.read_once(None)

    def test_bootloader_vectors_must_be_plausible(self):
        flash = bytearray(backup.FLASH_BYTES)
        struct.pack_into("<II", flash, 0, 0x20010000, 0x00000101)
        backup.plausible_vectors(flash)
        struct.pack_into("<I", flash, 4, 0x00000100)
        with self.assertRaisesRegex(ValueError, "reset vector"):
            backup.plausible_vectors(flash)

    def test_existing_backup_is_never_overwritten(self):
        with tempfile.TemporaryDirectory() as directory:
            first = Path(directory) / "flash-read-1.bin"
            first.write_bytes(b"keep")
            with patch("sys.argv", ["backup_flash_swd.py", "--output-dir", directory]), \
                 patch.object(backup, "read_once") as read:
                with self.assertRaises(SystemExit):
                    backup.main()
            read.assert_not_called()
            self.assertEqual(first.read_bytes(), b"keep")


if __name__ == "__main__":
    unittest.main()
