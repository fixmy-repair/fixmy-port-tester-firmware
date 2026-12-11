"""Exercise the full-flash recovery gate with synthetic, labeled dumps."""

import contextlib
from io import StringIO
from pathlib import Path
import struct
import tempfile
import unittest

from verify_flash_backup import APP_START, FLASH_BYTES, ORIGINAL_APP, check, load_flash_image


def hex_record(address: int, kind: int, payload: bytes) -> str:
    body = bytes((len(payload), address >> 8, address & 0xFF, kind)) + payload
    return ":" + (body + bytes((-sum(body) & 0xFF,))).hex().upper()


def write_full_hex(path: Path, data: bytes) -> None:
    lines = []
    for bank in range(FLASH_BYTES // 0x10000):
        lines.append(hex_record(0, 4, bank.to_bytes(2, "big")))
        for offset in range(0, 0x10000, 32):
            lines.append(hex_record(offset, 0, data[bank * 0x10000 + offset:bank * 0x10000 + offset + 32]))
    lines.append(hex_record(0, 1, b""))
    path.write_text("\n".join(lines) + "\n", encoding="ascii")


class BackupValidationTest(unittest.TestCase):
    def setUp(self) -> None:
        self.temp = tempfile.TemporaryDirectory(prefix="synthetic-tail-flash-")
        self.addCleanup(self.temp.cleanup)
        self.first = Path(self.temp.name) / "first.bin"
        self.second = Path(self.temp.name) / "second.bin"
        data = bytearray(b"\xff" * FLASH_BYTES)
        struct.pack_into("<II", data, 0, 0x1FFFE438, 0x00001001)
        data[APP_START : APP_START + ORIGINAL_APP.stat().st_size] = ORIGINAL_APP.read_bytes()
        self.first.write_bytes(data)
        self.second.write_bytes(data)

    def test_accepts_matching_full_dumps(self) -> None:
        with contextlib.redirect_stdout(StringIO()) as output:
            check(self.first, self.second)
        self.assertIn("Two independent readbacks are identical", output.getvalue())

    def test_rejects_mismatched_readback(self) -> None:
        data = bytearray(self.second.read_bytes())
        data[0x1234] ^= 1
        self.second.write_bytes(data)
        with self.assertRaisesRegex(ValueError, "differ at address 0x01234"):
            check(self.first, self.second)

    def test_rejects_application_mismatch(self) -> None:
        data = bytearray(self.first.read_bytes())
        data[APP_START + 800] ^= 1
        self.first.write_bytes(data)
        self.second.write_bytes(data)
        with self.assertRaisesRegex(ValueError, "0x0E320"):
            check(self.first, self.second)

    def test_accepts_complete_isp_hex_upload(self) -> None:
        uploaded = Path(self.temp.name) / "upload.hex"
        write_full_hex(uploaded, self.first.read_bytes())
        with contextlib.redirect_stdout(StringIO()) as output:
            check(self.first, uploaded)
        self.assertIn("Two independent readbacks are identical", output.getvalue())

    def test_rejects_sparse_hex_even_if_missing_bytes_would_be_ff(self) -> None:
        uploaded = Path(self.temp.name) / "sparse.hex"
        uploaded.write_text(hex_record(0, 0, b"\xff") + "\n" +
                            hex_record(0, 1, b"") + "\n", encoding="ascii")
        with self.assertRaisesRegex(ValueError, "incomplete flash upload"):
            load_flash_image(uploaded)

    def test_rejects_corrupt_hex_checksum(self) -> None:
        uploaded = Path(self.temp.name) / "corrupt.hex"
        uploaded.write_text(":0100000000FE\n" + hex_record(0, 1, b"") + "\n",
                            encoding="ascii")
        with self.assertRaisesRegex(ValueError, "checksum"):
            load_flash_image(uploaded)


if __name__ == "__main__":
    unittest.main()
