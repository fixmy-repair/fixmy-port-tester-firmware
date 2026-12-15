"""Check the read-only full-flash comparison before a physical SWD session."""

import sys
import unittest
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
sys.path.insert(0, str(ROOT / "protocol"))
from ota_protocol import staged_image_crc16  # noqa: E402
from analyze_flash_dump import (  # noqa: E402
    APP_BASE, BOOT_RECORD, FLASH_SIZE, STAGE_BASE, inspect,
)


class DumpAnalyzerTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        cls.failed = (ROOT / "build" / "first-flash-failed-updater.bin").read_bytes()
        cls.stock = (ROOT / "升级固件" / "USBFIX_V0.4.6.bin").read_bytes()

    def test_identifies_failed_candidate_in_application_and_staging(self) -> None:
        payload = self.failed[:-16]
        flash = bytearray(b"\xff" * FLASH_SIZE)
        flash[:APP_BASE] = bytes(range(256)) * (APP_BASE // 256)
        flash[APP_BASE:APP_BASE + len(payload)] = payload
        flash[STAGE_BASE:STAGE_BASE + len(payload)] = payload
        crc = staged_image_crc16(payload)
        flash[BOOT_RECORD:BOOT_RECORD + 8] = (
            bytes([0x5A]) + crc.to_bytes(2, "little") +
            len(payload).to_bytes(4, "little") + b"\x00")
        report = "\n".join(inspect(bytes(flash), bytes(flash),
                                   {"failed": self.failed, "stock": self.stock}))
        self.assertIn("failed application: match=True", report)
        self.assertIn("failed staging: match=True", report)
        self.assertIn("stock application: match=False", report)
        self.assertIn("stock staging: match=False", report)
        self.assertIn("match=True", report)
        self.assertIn("boot vectors: SP=0x03020100", report)
        self.assertIn("RESET=0x07060504 plausible=False", report)
        self.assertIn("application vectors: SP=0x2001C3F0 "
                      "RESET=0x00005295 plausible=True", report)

    def test_reports_erased_vectors_without_accepting_them(self) -> None:
        flash = b"\xff" * FLASH_SIZE
        report = "\n".join(inspect(flash, flash, {}))
        self.assertIn("boot vectors: SP=0xFFFFFFFF "
                      "RESET=0xFFFFFFFF plausible=False", report)
        self.assertIn("application vectors: SP=0xFFFFFFFF "
                      "RESET=0xFFFFFFFF plausible=False", report)

    def test_rejects_different_dumps(self) -> None:
        first = bytearray(b"\xff" * FLASH_SIZE)
        second = bytearray(first)
        second[0x4500] = 0
        with self.assertRaisesRegex(ValueError, "0x04500"):
            inspect(bytes(first), bytes(second), {})

    def test_rejects_short_dump(self) -> None:
        with self.assertRaisesRegex(ValueError, "512 KiB"):
            inspect(b"", b"", {})


if __name__ == "__main__":
    unittest.main()
