"""Build an OFFLINE 0x4000-0x5FFF recovery sector from two full SWD reads.

The Gen 2 application starts at 0x5000, halfway through an 8 KiB flash
sector. The first 4 KiB belong to the unread resident bootloader. This tool
does not access a probe or a serial port and never programs device flash.
It refuses to prepare a sector unless the two 512 KiB reads agree and the
boot reset vector is plausible. Inspect a real board before using its output.
"""

from __future__ import annotations

import argparse
import hashlib
import struct
import sys
from pathlib import Path

from analyze_flash_dump import APP_BASE, FLASH_SIZE, plausible_stack

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
sys.path.insert(0, str(ROOT / "protocol"))
from ota_plan import validate_image  # noqa: E402

SECTOR_BASE = 0x4000
SECTOR_SIZE = 0x2000
BOOT_IN_SECTOR = APP_BASE - SECTOR_BASE


def sha(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def prepare_sector(dump_a: bytes, dump_b: bytes, updater: bytes) -> bytes:
    if len(dump_a) != FLASH_SIZE or len(dump_b) != FLASH_SIZE:
        raise ValueError("two complete 512 KiB flash reads are required")
    if dump_a != dump_b:
        mismatch = next(index for index, (a, b) in
                        enumerate(zip(dump_a, dump_b)) if a != b)
        raise ValueError(f"flash reads differ at 0x{mismatch:05X}")
    boot = dump_a[:APP_BASE]
    if all(byte == 0xff for byte in boot) or all(byte == 0 for byte in boot):
        raise ValueError("boot region is erased or unreadable")
    stack, reset = struct.unpack_from("<II", boot)
    if not (plausible_stack(stack) and reset & 1 and
            0 <= (reset & ~1) < APP_BASE):
        raise ValueError("boot vectors are not plausible; inspect the dump")
    payload = validate_image(updater)
    if len(payload) < SECTOR_SIZE - BOOT_IN_SECTOR:
        raise ValueError("application payload does not fill the first sector")
    merged = bytearray(dump_a[SECTOR_BASE:SECTOR_BASE + SECTOR_SIZE])
    merged[BOOT_IN_SECTOR:] = payload[:SECTOR_SIZE - BOOT_IN_SECTOR]
    if merged[:BOOT_IN_SECTOR] != dump_a[SECTOR_BASE:APP_BASE]:
        raise AssertionError("bootloader bytes changed")
    if merged[BOOT_IN_SECTOR:] != payload[:SECTOR_SIZE - BOOT_IN_SECTOR]:
        raise AssertionError("application first-sector bytes differ")
    return bytes(merged)


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("dump_a", type=Path, help="first full SWD read")
    parser.add_argument("dump_b", type=Path, help="independent second read")
    parser.add_argument("updater", type=Path, help="validated application BIN")
    parser.add_argument("--output", type=Path,
                        help="local sector file; defaults to ignored 2ndGen/build")
    args = parser.parse_args()
    dump_a = args.dump_a.read_bytes()
    dump_b = args.dump_b.read_bytes()
    updater = args.updater.read_bytes()
    sector = prepare_sector(dump_a, dump_b, updater)
    destination = args.output or ROOT / "build" / (
        f"merged-0x4000-{sha(sector)[:12]}.bin")
    inputs = {path.resolve() for path in
              (args.dump_a, args.dump_b, args.updater)}
    if destination.resolve() in inputs:
        raise ValueError("output path must differ from both dumps and updater")
    if destination.exists():
        raise ValueError("output exists; choose a new file or compare it first")
    destination.parent.mkdir(parents=True, exist_ok=True)
    destination.write_bytes(sector)
    print(f"OFFLINE SECTOR ONLY: {destination}")
    print(f"full flash SHA-256: {sha(dump_a)}")
    print(f"preserved 0x4000-0x4FFF SHA-256: {sha(sector[:BOOT_IN_SECTOR])}")
    print(f"merged 0x4000-0x5FFF SHA-256: {sha(sector)}")
    print("No probe or serial port opened; no device flash changed.")
    print("Later application sectors, staging, and boot record are excluded.")


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError) as error:
        print(f"sector preparation stopped: {error}", file=sys.stderr)
        raise SystemExit(1)
