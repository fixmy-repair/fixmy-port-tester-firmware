"""Offline checks that trial programming is gated and sector scoped."""

import json
import tempfile
from pathlib import Path
from types import SimpleNamespace
import unittest
from unittest.mock import patch

from pyocd.flash.loader import FlashLoader

import install_trial_swd as installer


class FakeTarget:
    def __init__(self):
        self.halts = 0
        region = type("Region", (), {"start": 0, "length": installer.FLASH_BYTES,
                                     "sector_size": installer.SECTOR_BYTES})()
        self.memory_map = type("MemoryMap", (), {"get_boot_memory": lambda self: region})()

    def halt(self):
        self.halts += 1


class FakeSession:
    def __init__(self):
        self.board = type("Board", (), {"target": FakeTarget()})()
        self.entered = False
        self.exited = False

    def __enter__(self):
        self.entered = True
        return self

    def __exit__(self, *_):
        self.exited = True


class FakeProgrammer:
    calls = []

    def __init__(self, session, **options):
        self.calls.append(("init", session, options))

    def program(self, path, **options):
        data = Path(path).read_bytes() if Path(path).exists() else None
        self.calls.append(("program", path, options, data))


class InstallTests(unittest.TestCase):
    def setUp(self):
        self.original = bytes(installer.FLASH_BYTES)
        self.end = installer.APP_START + installer.SECTOR_BYTES
        self.trial = bytes([0xA5]) * installer.SECTOR_BYTES
        self.restore = self.original[installer.APP_START:self.end]
        self.manifest = {"sector_end_exclusive": self.end}
        self.expected = (self.original[:installer.APP_START] + self.trial +
                         self.original[self.end:])
        FakeProgrammer.calls = []

    def test_real_pyocd_programmer_buffers_sector_scoped_binary(self):
        # Exercise the installed pyOCD API without allowing a commit or probe access.
        target = SimpleNamespace(debug_sequence_delegate=None,
                                 memory_map=SimpleNamespace(),
                                 selected_core=SimpleNamespace(node_name="core0"))
        session = SimpleNamespace(board=SimpleNamespace(target=target),
                                  options={"hide_programming_progress": True})
        samples = ((installer.APP_START, b"trial-app"),
                   (installer.PREF_START, b"saved-prefs"))
        with tempfile.TemporaryDirectory() as directory:
            for address, data in samples:
                path = Path(directory) / f"image-{address:05x}.bin"
                path.write_bytes(data)
                with patch.object(FlashLoader, "add_data") as add_data, \
                     patch.object(FlashLoader, "commit") as commit:
                    programmer = installer.FileProgrammer(
                        session, chip_erase="sector", smart_flash=True,
                        trust_crc=False, keep_unwritten=True)
                    programmer.program(str(path), base_address=address)
                add_data.assert_called_once_with(address, list(data))
                commit.assert_called_once_with()
                self.assertEqual(programmer._loader._chip_erase, "sector")
                self.assertIs(programmer._loader._trust_crc, False)
                self.assertIs(programmer._loader._keep_unwritten, True)

    def test_trial_write_requires_exact_live_flash_and_sector_erase(self):
        session = FakeSession()
        with tempfile.TemporaryDirectory() as directory:
            with patch.object(installer.ConnectHelper, "session_with_chosen_probe",
                              return_value=session) as choose, \
                 patch.object(installer, "read_flash_ap",
                              side_effect=[self.original, self.expected]) as reads, \
                 patch.object(installer, "FileProgrammer", FakeProgrammer):
                installer.write_checked(None, "trial", self.original, self.trial,
                                        self.restore, self.manifest, Path(directory))
            self.assertEqual(reads.call_count, 2)
            self.assertTrue(session.entered and session.exited)
            self.assertEqual(session.board.target.halts, 1)
            options = choose.call_args.kwargs["options"]
            self.assertIs(options["auto_unlock"], False)
            self.assertIs(options["no_config"], True)
            self.assertIs(options["resume_on_disconnect"], False)
            self.assertEqual(options["chip_erase"], "sector")
            self.assertEqual(FakeProgrammer.calls[0][2]["chip_erase"], "sector")
            self.assertIs(FakeProgrammer.calls[0][2]["trust_crc"], False)
            self.assertEqual(FakeProgrammer.calls[1][0], "program")
            self.assertEqual(FakeProgrammer.calls[1][2]["base_address"], installer.APP_START)

    def test_mismatch_stops_before_programming(self):
        session = FakeSession()
        wrong = bytes([1]) + self.original[1:]
        with patch.object(installer.ConnectHelper, "session_with_chosen_probe",
                          return_value=session), \
             patch.object(installer, "read_flash_ap", return_value=wrong), \
             patch.object(installer, "FileProgrammer", FakeProgrammer):
            with self.assertRaisesRegex(RuntimeError, "no write made"):
                installer.write_checked(None, "trial", self.original, self.trial,
                                        self.restore, self.manifest, Path("unused"))
        self.assertEqual(FakeProgrammer.calls, [])
        self.assertTrue(session.exited)

    def test_restore_accepts_complete_trial_state(self):
        session = FakeSession()
        with patch.object(installer.ConnectHelper, "session_with_chosen_probe",
                          return_value=session), \
             patch.object(installer, "read_flash_ap",
                          side_effect=[self.expected, self.original]), \
             patch.object(installer, "FileProgrammer", FakeProgrammer):
            installer.write_checked(None, "restore", self.original, self.trial,
                                    self.restore, self.manifest, Path("unused"))
        self.assertIn("restore-app-sectors.bin", FakeProgrammer.calls[1][1])

    def test_restore_accepts_interrupted_trial_within_staged_sectors(self):
        session = FakeSession()
        partial = bytearray(self.original)
        partial[installer.APP_START + 17] = 0xA5
        partial[self.end - 1] = 0xA5
        with patch.object(installer.ConnectHelper, "session_with_chosen_probe",
                          return_value=session), \
             patch.object(installer, "read_flash_ap",
                          side_effect=[bytes(partial), self.original]), \
             patch.object(installer, "FileProgrammer", FakeProgrammer):
            installer.write_checked(None, "restore", self.original, self.trial,
                                    self.restore, self.manifest, Path("unused"))
        self.assertIn("restore-app-sectors.bin", FakeProgrammer.calls[1][1])

    def test_restore_recovers_changed_preferences_and_partial_trial(self):
        session = FakeSession()
        live = bytearray(self.original)
        live[installer.PREF_START] = 0xA5
        live[installer.APP_START - 1] = 0x5A
        live[installer.APP_START + 17] = 0xA5
        after_prefs = bytearray(live)
        after_prefs[installer.PREF_START:installer.APP_START] = self.original[
            installer.PREF_START:installer.APP_START]
        with patch.object(installer.ConnectHelper, "session_with_chosen_probe",
                          return_value=session), \
             patch.object(installer, "read_flash_ap",
                          side_effect=[bytes(live), bytes(after_prefs), self.original]), \
             patch.object(installer, "FileProgrammer", FakeProgrammer):
            installer.write_checked(None, "restore", self.original, self.trial,
                                    self.restore, self.manifest, Path("unused"))
        programs = [call for call in FakeProgrammer.calls if call[0] == "program"]
        self.assertEqual(len(programs), 2)
        self.assertEqual(programs[0][2]["base_address"], installer.PREF_START)
        self.assertEqual(programs[0][3], self.original[installer.PREF_START:installer.APP_START])
        self.assertEqual(programs[1][2]["base_address"], installer.APP_START)
        self.assertEqual(session.board.target.halts, 2)

    def test_restore_stops_if_preference_verification_fails(self):
        session = FakeSession()
        live = bytearray(self.original)
        live[installer.PREF_START] = 0xA5
        after_prefs = bytearray(live)
        after_prefs[0] = 1
        with patch.object(installer.ConnectHelper, "session_with_chosen_probe",
                          return_value=session), \
             patch.object(installer, "read_flash_ap",
                          side_effect=[bytes(live), bytes(after_prefs)]), \
             patch.object(installer, "FileProgrammer", FakeProgrammer):
            with self.assertRaisesRegex(RuntimeError, "Preference restore verification failed"):
                installer.write_checked(None, "restore", self.original, self.trial,
                                        self.restore, self.manifest, Path("unused"))
        programs = [call for call in FakeProgrammer.calls if call[0] == "program"]
        self.assertEqual(len(programs), 1)
        self.assertEqual(programs[0][2]["base_address"], installer.PREF_START)
        self.assertEqual(session.board.target.halts, 1)

    def test_short_post_write_read_reports_verification_failure(self):
        session = FakeSession()
        with patch.object(installer.ConnectHelper, "session_with_chosen_probe",
                          return_value=session), \
             patch.object(installer, "read_flash_ap",
                          side_effect=[self.original, self.expected[:100]]), \
             patch.object(installer, "FileProgrammer", FakeProgrammer):
            with self.assertRaisesRegex(RuntimeError,
                                        "Post-write full-flash verification failed at 0x00064"):
                installer.write_checked(None, "trial", self.original, self.trial,
                                        self.restore, self.manifest, Path("unused"))
        self.assertEqual(session.board.target.halts, 1)

    def test_restore_rejects_changes_outside_staged_sectors(self):
        for address in (installer.PREF_START - 1, self.end):
            session = FakeSession()
            changed = bytearray(self.expected)
            changed[address] = 1
            FakeProgrammer.calls = []
            with patch.object(installer.ConnectHelper, "session_with_chosen_probe",
                              return_value=session), \
                 patch.object(installer, "read_flash_ap", return_value=bytes(changed)), \
                 patch.object(installer, "FileProgrammer", FakeProgrammer):
                with self.assertRaisesRegex(RuntimeError, "outside preference and staged app sectors"):
                    installer.write_checked(None, "restore", self.original,
                                            self.trial, self.restore,
                                            self.manifest, Path("unused"))
            self.assertEqual(FakeProgrammer.calls, [])

    def test_no_probe_stops_before_programming(self):
        with patch.object(installer.ConnectHelper, "session_with_chosen_probe",
                          return_value=None), \
             patch.object(installer, "FileProgrammer", FakeProgrammer):
            with self.assertRaisesRegex(RuntimeError, "No matching SWD"):
                installer.write_checked(None, "trial", self.original, self.trial,
                                        self.restore, self.manifest, Path("unused"))
        self.assertEqual(FakeProgrammer.calls, [])

    def test_staged_image_tampering_stops_before_probe(self):
        with tempfile.TemporaryDirectory() as directory:
            output = Path(directory)
            (output / "trial-app-sectors.bin").write_bytes(self.trial)
            (output / "restore-app-sectors.bin").write_bytes(self.restore)
            (output / "trial-manifest.json").write_text(
                json.dumps(self.manifest), encoding="utf-8")
            with patch.object(installer, "plan",
                              return_value=(self.trial, self.restore, self.manifest)), \
                 patch.object(installer, "load_flash_image", return_value=self.original), \
                 patch.object(installer.ConnectHelper, "session_with_chosen_probe") as choose:
                loaded = installer.load_plan(Path("first"), Path("second"),
                                             Path("elf"), Path("bin"), output)
                self.assertEqual(loaded[0], self.original)
                (output / "trial-app-sectors.bin").write_bytes(b"altered")
                with self.assertRaisesRegex(ValueError, "do not match"):
                    installer.load_plan(Path("first"), Path("second"),
                                        Path("elf"), Path("bin"), output)
            choose.assert_not_called()


if __name__ == "__main__":
    unittest.main()
