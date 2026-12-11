"""Check that recovered GBK menu text has glyphs in the original font tables."""

from pathlib import Path
import struct

from extract_fonts import BASE, IMAGE, MENU_TEXT, EXPECTED_SHA256
import hashlib


def glyph_keys(image: bytes, literal: int, count: int, stride: int) -> set[bytes]:
    address = struct.unpack_from("<I", image, literal - BASE)[0]
    offset = address - BASE
    return {image[offset + index * stride : offset + index * stride + 2]
            for index in range(count)}


def main() -> None:
    image = IMAGE.read_bytes()
    assert hashlib.sha256(image).hexdigest() == EXPECTED_SHA256
    keys = {
        16: glyph_keys(image, 0x1629C, 70, 34),
        24: glyph_keys(image, 0x16374, 54, 74),
    }
    checked = 0
    for name, address in MENU_TEXT:
        start = address - BASE
        data = image[start : image.index(0, start)]
        height = 16 if name.endswith("title") or name in ("menu_back", "menu_battery_low") else 24
        offset = 0
        while offset < len(data):
            if data[offset] >= 0x80:
                glyph = data[offset : offset + 2]
                if glyph not in keys[height]:
                    raise SystemExit(f"{name}: missing {height}px glyph {glyph.hex()}")
                checked += 1
                offset += 2
            else:
                offset += 1
    print(f"All {checked} original GBK glyph uses have matching font records")


if __name__ == "__main__":
    main()
