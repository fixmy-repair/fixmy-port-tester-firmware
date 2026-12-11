"""Validate two independent read-only dumps of the connected HC32F460 flash.

This tool never opens a device or writes flash. It accepts 512 KiB raw dumps
from pyOCD or complete Intel HEX uploads from the XHSC ISP utility.
"""

import argparse
import hashlib
from pathlib import Path
import struct


ROOT = Path(__file__).resolve().parent.parent
ORIGINAL_APP = ROOT / "resources" / "Tail-YCS.bin"
FLASH_BYTES = 0x80000
APP_START = 0xE000
SRAM_START = 0x1FFF8000
SRAM_END = 0x20027000
ORIGINAL_SHA256 = "0901d3b9d4e3b1c183e06f95b6c55267b4867f0a1583114b585e64f3842c39a0"


def sha256(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def load_flash_image(path: Path) -> bytes:
    if path.suffix.lower() != ".hex":
        data = path.read_bytes()
        if len(data) != FLASH_BYTES:
            raise ValueError(f"{path.name} must contain exactly 524288 bytes")
        return data

    flash = bytearray(FLASH_BYTES)
    seen = bytearray(FLASH_BYTES)
    base = 0
    eof = False
    for line_number, line in enumerate(path.read_text(encoding="ascii").splitlines(), 1):
        if not line.strip():
            continue
        if eof or not line.startswith(":"):
            raise ValueError(f"{path.name}:{line_number}: invalid record after EOF or missing colon")
        try:
            record = bytes.fromhex(line[1:])
        except ValueError as error:
            raise ValueError(f"{path.name}:{line_number}: invalid HEX digits") from error
        if len(record) < 5 or len(record) != record[0] + 5 or sum(record) & 0xFF:
            raise ValueError(f"{path.name}:{line_number}: invalid record length or checksum")
        count = record[0]
        offset = (record[1] << 8) | record[2]
        kind = record[3]
        payload = record[4:-1]
        if kind == 0:
            start = base + offset
            end = start + count
            if end > FLASH_BYTES:
                raise ValueError(f"{path.name}:{line_number}: data outside MCU flash")
            for address, value in enumerate(payload, start):
                if seen[address] and flash[address] != value:
                    raise ValueError(f"{path.name}:{line_number}: conflicting byte at 0x{address:05X}")
                flash[address] = value
                seen[address] = 1
        elif kind == 1 and count == 0 and offset == 0:
            eof = True
        elif kind == 2 and count == 2 and offset == 0:
            base = int.from_bytes(payload, "big") << 4
        elif kind == 4 and count == 2 and offset == 0:
            base = int.from_bytes(payload, "big") << 16
        elif kind in (3, 5) and count == 4 and offset == 0:
            pass  # Optional execution-address records do not contain flash.
        else:
            raise ValueError(f"{path.name}:{line_number}: unsupported HEX record type {kind}")
    if not eof:
        raise ValueError(f"{path.name}: missing EOF record")
    covered = seen.count(1)
    if covered != FLASH_BYTES:
        raise ValueError(f"{path.name}: incomplete flash upload ({covered}/{FLASH_BYTES} bytes)")
    return bytes(flash)


def check(first: Path, second: Path) -> None:
    if first.resolve() == second.resolve():
        raise ValueError("Two different readback files are required")
    image = ORIGINAL_APP.read_bytes()
    if sha256(image) != ORIGINAL_SHA256:
        raise ValueError("Supplied application image changed")
    a, b = load_flash_image(first), load_flash_image(second)
    if a != b:
        mismatch = next(i for i, (left, right) in enumerate(zip(a, b)) if left != right)
        raise ValueError(f"Two flash reads differ at address 0x{mismatch:05X}")
    app = a[APP_START : APP_START + len(image)]
    if app != image:
        mismatch = next(i for i, (left, right) in enumerate(zip(app, image)) if left != right)
        raise ValueError(f"Live application differs from supplied image at 0x{APP_START + mismatch:05X}")
    boot = a[:APP_START]
    stack, reset = struct.unpack_from("<II", boot)
    if not (SRAM_START <= stack <= SRAM_END and stack % 8 == 0):
        raise ValueError(f"Bootloader stack vector is implausible: 0x{stack:08X}")
    if not (reset & 1 and 0 < (reset & ~1) < APP_START):
        raise ValueError(f"Bootloader reset vector is implausible: 0x{reset:08X}")
    if boot.count(0xFF) == len(boot) or boot.count(0) == len(boot):
        raise ValueError("Bootloader region appears blank")
    print(f"Full flash: {len(a)} bytes; SHA256 {sha256(a)}")
    print(f"Bootloader region: 0x00000-0x0DFFF; stack 0x{stack:08X}; reset 0x{reset:08X}")
    print(f"Application: exact {len(image)}-byte match at 0x{APP_START:05X}")
    print("Two independent readbacks are identical")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("first", type=Path, help="first full flash dump")
    parser.add_argument("second", type=Path, help="second full flash dump")
    args = parser.parse_args()
    try:
        check(args.first, args.second)
    except (OSError, ValueError) as error:
        parser.exit(1, f"Backup validation failed: {error}\n")
