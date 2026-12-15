"""Verify offline Gen 2 sector assembly preserves resident boot bytes."""

import struct
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

from prepare_merged_sector import (
    APP_BASE, BOOT_IN_SECTOR, FLASH_SIZE, SECTOR_BASE, SECTOR_SIZE,
    prepare_sector,
)

ROOT = Path(__file__).resolve().parent.parent


class MergedSectorTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        cls.stock = (ROOT / "升级固件" / "USBFIX_V0.4.6.bin").read_bytes()

    @staticmethod
    def synthetic_dump() -> bytes:
        flash = bytearray(b"\xff" * FLASH_SIZE)
        struct.pack_into("<II", flash, 0, 0x2001c3f0, 0x00001295)
        flash[SECTOR_BASE:APP_BASE] = bytes(range(256)) * 16
        return bytes(flash)

    def test_preserves_bootloader_half_and_replaces_application_half(self) -> None:
        dump = self.synthetic_dump()
        sector = prepare_sector(dump, dump, self.stock)
        self.assertEqual(len(sector), SECTOR_SIZE)
        self.assertEqual(sector[:BOOT_IN_SECTOR], dump[SECTOR_BASE:APP_BASE])
        self.assertEqual(sector[BOOT_IN_SECTOR:],
                         self.stock[:SECTOR_SIZE - BOOT_IN_SECTOR])

    def test_rejects_disagreeing_or_short_flash_reads(self) -> None:
        dump = self.synthetic_dump()
        changed = bytearray(dump)
        changed[0x4500] ^= 1
        with self.assertRaisesRegex(ValueError, "0x04500"):
            prepare_sector(dump, bytes(changed), self.stock)
        with self.assertRaisesRegex(ValueError, "512 KiB"):
            prepare_sector(dump[:-1], dump, self.stock)

    def test_rejects_unreadable_boot_region_and_invalid_image(self) -> None:
        blank = b"\xff" * FLASH_SIZE
        with self.assertRaisesRegex(ValueError, "boot region"):
            prepare_sector(blank, blank, self.stock)
        dump = self.synthetic_dump()
        tampered = bytearray(self.stock)
        tampered[0x400] ^= 1
        with self.assertRaisesRegex(ValueError, "checksum mismatch"):
            prepare_sector(dump, dump, bytes(tampered))

    def test_command_writes_only_the_requested_sector_file(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            folder = Path(temporary)
            dump = self.synthetic_dump()
            first = folder / "first.bin"
            second = folder / "second.bin"
            output = folder / "sector.bin"
            first.write_bytes(dump)
            second.write_bytes(dump)
            process = subprocess.run([
                sys.executable, str(ROOT / "recovered" /
                                    "prepare_merged_sector.py"),
                str(first), str(second),
                str(ROOT / "升级固件" / "USBFIX_V0.4.6.bin"),
                "--output", str(output),
            ], capture_output=True, text=True)
            self.assertEqual(process.returncode, 0, process.stderr)
            self.assertEqual(output.read_bytes(),
                             prepare_sector(dump, dump, self.stock))
            self.assertEqual(first.read_bytes(), dump)
            self.assertEqual(second.read_bytes(), dump)
            self.assertIn("No probe or serial port opened", process.stdout)


if __name__ == "__main__":
    unittest.main()
