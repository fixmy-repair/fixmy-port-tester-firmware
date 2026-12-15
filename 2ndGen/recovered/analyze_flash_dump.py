"""Compare two read-only Gen 2 SWD dumps with reference updater images.

This tool never writes device flash. Keep private dumps under 2ndGen/build so
they are excluded from Git. Both dumps must be complete and byte-identical.
"""

from __future__ import annotations

import argparse
import hashlib
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
sys.path.insert(0, str(ROOT / "protocol"))
from ota_plan import validate_image  # noqa: E402
from ota_protocol import staged_image_crc16  # noqa: E402

FLASH_SIZE = 0x80000
APP_BASE = 0x5000
STAGE_BASE = 0x28000
BOOT_RECORD = 0x7F000


def sha(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def matching_prefix(left: bytes, right: bytes) -> int:
    for index, (a, b) in enumerate(zip(left, right)):
        if a != b:
            return index
    return min(len(left), len(right))


def plausible_stack(value: int) -> bool:
    """Check only the broad SRAM address/alignment range, not board wiring."""
    return 0x1fff0000 <= value < 0x20080000 and value % 8 == 0


def vector_report(image: bytes, offset: int, lower: int,
                  upper: int, label: str) -> str:
    stack, reset = struct.unpack_from("<II", image, offset)
    reset_address = reset & ~1
    plausible = plausible_stack(stack) and bool(reset & 1) and (
        lower <= reset_address < upper)
    return (f"{label} vectors: SP=0x{stack:08X} RESET=0x{reset:08X} "
            f"plausible={plausible}")


def inspect(dump_a: bytes, dump_b: bytes, images: dict[str, bytes]) -> list[str]:
    if len(dump_a) != FLASH_SIZE or len(dump_b) != FLASH_SIZE:
        raise ValueError("each dump must contain exactly 512 KiB of main flash")
    if dump_a != dump_b:
        mismatch = matching_prefix(dump_a, dump_b)
        raise ValueError(f"SWD dumps differ at 0x{mismatch:05X}; do not erase")

    report = [f"full flash SHA-256: {sha(dump_a)}",
              f"boot region 0x00000-0x04FFF SHA-256: {sha(dump_a[:APP_BASE])}"]
    if all(byte == 0xFF for byte in dump_a[:APP_BASE]):
        report.append("boot region is all 0xFF; no recovery write is prepared")
    if all(byte == 0 for byte in dump_a[:APP_BASE]):
        report.append("boot region is all zero; check read protection or dump tool")
    report.append(vector_report(dump_a, 0, 0, APP_BASE, "boot"))
    report.append(vector_report(dump_a, APP_BASE, APP_BASE, STAGE_BASE,
                                "application"))

    record = dump_a[BOOT_RECORD:BOOT_RECORD + 8]
    report.append(f"boot record at 0x{BOOT_RECORD:05X}: {record.hex(' ')}")
    if record[0] == 0x5A and record[7] == 0:
        size = struct.unpack_from("<I", record, 3)[0]
        crc = struct.unpack_from("<H", record, 1)[0]
        if size <= 0x24000:
            calculated = staged_image_crc16(dump_a[STAGE_BASE:STAGE_BASE + size])
            report.append(f"boot record: size={size}, CRC=0x{crc:04X}, "
                          f"staged CRC=0x{calculated:04X}, "
                          f"match={crc == calculated}")
        else:
            report.append(f"boot record size {size} exceeds available flash")

    for name, image in images.items():
        payload = validate_image(image)
        for label, address in (("application", APP_BASE), ("staging", STAGE_BASE)):
            actual = dump_a[address:address + len(payload)]
            prefix = matching_prefix(actual, payload)
            report.append(f"{name} {label}: match={prefix == len(payload)}, "
                          f"matching prefix={prefix}/{len(payload)} bytes")
    return report


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("dump_a", type=Path, help="first full 512 KiB SWD read")
    parser.add_argument("dump_b", type=Path, help="independent second read")
    parser.add_argument("--failed-image", type=Path,
                        default=ROOT / "build" / "first-flash-failed-updater.bin")
    parser.add_argument("--stock-image", type=Path,
                        default=ROOT / "升级固件" / "USBFIX_V0.4.6.bin")
    parser.add_argument("--candidate-image", type=Path,
                        help="optional corrected offline updater BIN")
    args = parser.parse_args()
    images = {"failed-candidate": args.failed_image.read_bytes(),
              "stock": args.stock_image.read_bytes()}
    if args.candidate_image is not None:
        images["corrected-candidate"] = args.candidate_image.read_bytes()
    for line in inspect(args.dump_a.read_bytes(), args.dump_b.read_bytes(), images):
        print(line)
    print("READ ONLY: no flash operation performed")


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError) as error:
        print(f"analysis stopped: {error}", file=sys.stderr)
        raise SystemExit(1)
