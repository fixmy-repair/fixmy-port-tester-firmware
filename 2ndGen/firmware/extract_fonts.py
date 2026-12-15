"""Extract stock ASCII glyph tables from the supplied second-gen BIN.

The binary is user-supplied. The generated include is a local reconstruction
asset for the standalone display renderer; this script never writes firmware.
"""

from __future__ import annotations

import hashlib
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
IMAGE = HERE.parent / "升级固件" / "USBFIX_V0.4.6.bin"
OUTPUT = HERE / "stock_fonts.inc"
IMAGE_BASE = 0x5000
EXPECTED_SHA256 = "ea1465b623be5e1831f4957b96b317403850b6a27d6f250d7e91c597137e64e7"
TABLES = (
    ("font_6x12", 0x9fd0, 6, 12),
    ("font_8x16", 0x9fd4, 8, 16),
    ("font_12x24", 0x9fd8, 12, 24),
    ("font_16x32", 0x9fdc, 16, 32),
)


def extract() -> str:
    image = IMAGE.read_bytes()
    digest = hashlib.sha256(image).hexdigest()
    if digest != EXPECTED_SHA256:
        raise ValueError(f"Unexpected stock BIN SHA256: {digest}")
    sections = [
        "/* Generated from the supplied USBFIX_V0.4.6.bin by extract_fonts.py.",
        f" * Source SHA256: {digest}",
        " * ASCII 0x20-0x7E; each row is low-bit-first, as in stock 0x9E88. */",
        "",
    ]
    previous_end = None
    for name, literal, width, height in TABLES:
        address = struct.unpack_from("<I", image, literal - IMAGE_BASE)[0]
        if previous_end is not None and address != previous_end:
            raise ValueError(f"Unexpected {name} font boundary 0x{address:X}")
        length = 95 * height * ((width + 7) // 8)
        start = address - IMAGE_BASE
        end = start + length
        if start < 0 or end > len(image) - 16:
            raise ValueError(f"{name} exceeds stock application")
        data = image[start:end]
        sections.append(f"/* {name}: flash 0x{address:05X}, {length} bytes. */")
        sections.append(f"static const uint8_t {name}[{length}] = {{")
        for offset in range(0, length, 16):
            values = ", ".join(f"0x{value:02x}" for value in data[offset:offset + 16])
            sections.append(f"    {values},")
        sections.append("};")
        sections.append("")
        previous_end = address + length
    return "\n".join(sections) + "\n"


if __name__ == "__main__":
    generated = extract()
    if "--check" in sys.argv:
        if not OUTPUT.exists() or OUTPUT.read_text(encoding="utf-8") != generated:
            raise SystemExit("stock_fonts.inc differs from the supplied BIN")
        print("stock_fonts.inc matches the supplied BIN")
    else:
        OUTPUT.write_text(generated, encoding="utf-8")
        print(f"wrote {OUTPUT}")
