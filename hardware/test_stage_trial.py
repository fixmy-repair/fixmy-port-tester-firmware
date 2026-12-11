"""Exercise the offline trial plan against a complete synthetic flash backup."""

import hashlib
import json
from pathlib import Path
import struct
import tempfile
import unittest
from unittest.mock import patch

from stage_trial import (APP_START, FLASH_BYTES, ROOT, SECTOR_BYTES,
                         check_cleared_tail_references, stage, tail_literals)
from install_trial_swd import load_plan


class TrialStageTests(unittest.TestCase):
    def test_code_literal_into_erased_tail_is_rejected(self):
        listing = ("    10000: 00035001 \t.word\t0x00035001\n"
                   "    10004: 000323b4 \t.word\t0x000323b4\n"
                   "    26198: 00036080 \t.byte\t0x80\n")
        self.assertEqual(tail_literals(listing, 0x324C4, 0x3A0C8),
                         [(0x10000, 0x35001)])
        with patch("stage_trial.subprocess.check_output", return_value=listing):
            with self.assertRaisesRegex(ValueError, "erased old app tail"):
                check_cleared_tail_references(Path("unused.elf"), 0x324C4, 0x3A0C8)

    def test_sector_scoped_trial_and_restore(self):
        elf = ROOT / "build" / "firmware" / "prototype.elf"
        candidate_bin = ROOT / "build" / "firmware" / "prototype.bin"
        if not elf.exists() or not candidate_bin.exists():
            self.skipTest("Run firmware/link_prototype.ps1 first")
        supplied = (ROOT / "resources" / "Tail-YCS.bin").read_bytes()
        candidate = candidate_bin.read_bytes()
        original = bytearray(b"\xff" * FLASH_BYTES)
        struct.pack_into("<II", original, 0, 0x20010000, 0x00000101)
        original[APP_START:APP_START + len(supplied)] = supplied
        original[APP_START + len(supplied) + 3] = 0x77
        end = (APP_START + max(len(candidate), len(supplied)) +
               SECTOR_BYTES - 1) // SECTOR_BYTES * SECTOR_BYTES
        cleared = max(0, len(supplied) - len(candidate))

        with tempfile.TemporaryDirectory() as directory:
            folder = Path(directory)
            first = folder / "first.bin"
            second = folder / "second.bin"
            first.write_bytes(original)
            second.write_bytes(original)
            output = folder / "trial"
            manifest = stage(first, second, elf, candidate_bin, output)
            loaded_original, loaded_trial, loaded_restore, loaded_manifest = load_plan(
                first, second, elf, candidate_bin, output)
            trial = (output / "trial-app-sectors.bin").read_bytes()
            restore = (output / "restore-app-sectors.bin").read_bytes()

            self.assertEqual(loaded_original, original)
            self.assertEqual((loaded_trial, loaded_restore, loaded_manifest),
                             (trial, restore, manifest))
            recovery = load_plan(first, second, folder / "removed.elf",
                                 folder / "removed.bin", output, "restore")
            self.assertEqual(recovery, (bytes(original), trial, restore, manifest))
            self.assertEqual(len(trial), end - APP_START)
            self.assertEqual(trial[:len(candidate)], candidate)
            self.assertEqual(trial[len(candidate):len(candidate) + cleared],
                             b"\xff" * cleared)
            self.assertEqual(trial[len(candidate) + cleared:],
                             original[APP_START + len(candidate) + cleared:end])
            self.assertEqual(restore, original[APP_START:end])
            self.assertEqual(manifest["sector_end_exclusive"], end)
            self.assertEqual(manifest["original_application_bytes"], len(supplied))
            self.assertEqual(manifest["cleared_legacy_bytes"], cleared)
            self.assertEqual(manifest["trial_sectors_sha256"], hashlib.sha256(trial).hexdigest())
            self.assertEqual(manifest["restore_sectors_sha256"], hashlib.sha256(restore).hexdigest())
            expected = original[:APP_START] + trial + original[end:]
            self.assertEqual(manifest["expected_trial_full_sha256"],
                             hashlib.sha256(expected).hexdigest())

            with self.assertRaisesRegex(ValueError, "already exist"):
                stage(first, second, elf, candidate_bin, output)
            self.assertEqual((output / "trial-app-sectors.bin").read_bytes(), trial)
            if cleared:
                mixed = bytearray(trial)
                stale_offset = next(i for i in range(len(candidate), len(supplied))
                                    if supplied[i] != 0xFF)
                mixed[stale_offset] = supplied[stale_offset]
                altered_manifest = dict(manifest)
                altered_manifest["trial_sectors_sha256"] = hashlib.sha256(mixed).hexdigest()
                altered_full = original[:APP_START] + mixed + original[end:]
                altered_manifest["expected_trial_full_sha256"] = hashlib.sha256(
                    altered_full).hexdigest()
                (output / "trial-app-sectors.bin").write_bytes(mixed)
                (output / "trial-manifest.json").write_text(
                    json.dumps(altered_manifest), encoding="utf-8")
                with self.assertRaisesRegex(ValueError, "does not match validated backups"):
                    load_plan(first, second, folder / "removed.elf",
                              folder / "removed.bin", output, "restore")
                (output / "trial-app-sectors.bin").write_bytes(trial)
                (output / "trial-manifest.json").write_text(
                    json.dumps(manifest), encoding="utf-8")
            (output / "trial-app-sectors.bin").write_bytes(b"\x00" + trial[1:])
            with self.assertRaisesRegex(ValueError, "does not match"):
                load_plan(first, second, folder / "removed.elf",
                          folder / "removed.bin", output, "restore")


if __name__ == "__main__":
    unittest.main()
