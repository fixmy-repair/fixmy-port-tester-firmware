"""Build a second-generation updater BIN from an application payload.

This creates a file only. It never opens a serial port or touches the tester.
"""

from __future__ import annotations

import argparse
import struct
from pathlib import Path

from ota_protocol import IMAGE_DESCRIPTOR, ROOT, STOCK_IMAGE, image_crc32


APP_BASE = 0x5000
STAGING_BASE = 0x28000
MAX_APP_SIZE = STAGING_BASE - APP_BASE


def make_image(payload: bytes, version: int, hardware: int = 0, kind: int = 21) -> bytes:
    if len(payload) < 0x300:
        raise ValueError("application is too small to contain stock-style vectors")
    if len(payload) > MAX_APP_SIZE:
        raise ValueError(
            f"application crosses the staging boundary at 0x{STAGING_BASE:x}"
        )
    stack, reset = struct.unpack_from("<II", payload)
    if not (0x20000000 <= stack < 0x20080000 and stack % 8 == 0):
        raise ValueError(f"invalid stack pointer: 0x{stack:08x}")
    if not (reset & 1 and APP_BASE + 0x280 <= (reset & ~1) < APP_BASE + len(payload)):
        raise ValueError(f"reset vector is outside the 0x5000 application: 0x{reset:08x}")
    for label, value in (("type", kind), ("firmware version", version), ("hardware version", hardware)):
        if not 0 <= value <= 255:
            raise ValueError(f"{label} must fit in one byte")
    descriptor = IMAGE_DESCRIPTOR.pack(
        kind,
        version,
        hardware,
        0,
        len(payload),
        image_crc32(payload),
        sum(payload) & 0xFFFFFFFF,
    )
    return payload + descriptor


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("payload", type=Path)
    parser.add_argument("output", type=Path)
    parser.add_argument("--version", required=True, type=int)
    parser.add_argument("--hardware", type=int, default=0)
    parser.add_argument("--type", type=int, default=21)
    args = parser.parse_args()
    output = args.output.resolve()
    if not output.is_relative_to(ROOT) or output == STOCK_IMAGE.resolve():
        parser.error("output must be inside 2ndGen and cannot replace the stock BIN")
    image = make_image(args.payload.read_bytes(), args.version, args.hardware, args.type)
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_bytes(image)
    print(f"wrote {output} ({len(image)} bytes)")


if __name__ == "__main__":
    main()
