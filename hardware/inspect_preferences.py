"""Inspect Tail Plug preference sectors in a complete, read-only flash dump."""

import argparse
from dataclasses import dataclass
from pathlib import Path

from verify_flash_backup import load_flash_image

SECTOR_SIZE = 0x2000
SECTORS = (("A", 0xA000), ("B", 0xC000))
MENU_IDS = {5: "Language", 6: "Shutdown", 7: "Default home",
            8: "Rotation", 9: "Initialization"}
VERSION_ID = 0
IMAGE_VERSION = b"0101043"


@dataclass(frozen=True)
class Record:
    sector: str
    address: int
    status: int
    ident: int
    value: bytes
    checksum_ok: bool


def marker_name(raw: bytes) -> str:
    raw = bytes(raw)
    return {
        b"\x55\x55\xaa\xaa": "active",
        b"\x00\x00\x00\x00": "retired",
        b"\xff\xff\xff\xff": "erased",
    }.get(raw, f"unknown ({raw.hex()})")


def parse_sector(data: bytes, name: str, base: int) -> tuple[str, list[Record]]:
    if len(data) != SECTOR_SIZE:
        raise ValueError(f"sector {name} must contain {SECTOR_SIZE} bytes")
    marker = marker_name(data[:4])
    records = []
    offset = 4
    while offset + 4 <= SECTOR_SIZE - 4:
        status, ident, length, checksum = data[offset:offset + 4]
        padded = (length + 3) & ~3
        end = offset + 4 + padded
        if end > SECTOR_SIZE - 4:
            break
        if status in (0xFF, 0xAC) and ident != 0xFF and length:
            value = data[offset + 4:offset + 4 + length]
            expected = status ^ ident ^ length
            for byte in value:
                expected ^= byte
            # Supersession changes only status FF -> AC; checksum still
            # describes the original FF header.
            if status == 0xAC:
                expected ^= 0xAC ^ 0xFF
            records.append(Record(name, base + offset, status, ident,
                                  value, checksum == expected))
        offset = end
    return marker, records


def inspect(image: bytes) -> str:
    if len(image) != 0x80000:
        raise ValueError("inspection requires a complete 512 KiB flash image")
    parsed = [parse_sector(image[base:base + SECTOR_SIZE], name, base)
              for name, base in SECTORS]
    lines = ["Preference sectors (read-only inspection):"]
    for (name, _), (marker, records) in zip(SECTORS, parsed):
        active = sum(record.status == 0xFF for record in records)
        lines.append(f"  {name}: {marker}; {len(records)} records, {active} active")
    all_records = [record for _, records in parsed for record in records]
    versions = [record for record in all_records
                if record.ident == VERSION_ID and record.status == 0xFF
                and len(record.value) == len(IMAGE_VERSION)]
    if versions:
        chosen = versions[0]  # Same A-first selection as the original reader.
        shown = chosen.value.decode("ascii", errors="replace")
        lines.append(f"  ID 0 Version: {shown!r} from {chosen.sector} "
                     f"0x{chosen.address:04X}; {len(versions)} active copy/copies")
        if chosen.value != IMAGE_VERSION:
            lines.append(f"  Version differs from image: {IMAGE_VERSION.decode('ascii')}")
    else:
        lines.append("  ID 0 Version: absent")
    for ident, label in MENU_IDS.items():
        candidates = [record for record in all_records
                      if record.ident == ident and record.status == 0xFF
                      and len(record.value) == 1]
        if candidates:
            chosen = candidates[0]  # Original firmware searches A before B.
            value = chosen.value[0]
            shown = f"{value} (0x{value:02X})"
            lines.append(f"  ID {ident} {label}: {shown} from {chosen.sector} "
                         f"0x{chosen.address:04X}; "
                         f"{len(candidates)} active copy/copies")
        else:
            lines.append(f"  ID {ident} {label}: absent")
    bad = [record for record in all_records if not record.checksum_ok]
    if bad:
        addresses = ", ".join(f"0x{record.address:04X}" for record in bad[:8])
        lines.append(f"  Checksum anomalies: {len(bad)} ({addresses})")
    tracked_ids = (VERSION_ID, *MENU_IDS)
    masked = [ident for ident in tracked_ids if any(
        record.ident == ident and record.status == 0xFF and record.sector == "A"
        for record in all_records) and any(
        record.ident == ident and record.status == 0xFF and record.sector == "B"
        for record in all_records)]
    if masked:
        lines.append("  A-first reader masks B copies for IDs: " +
                     ", ".join(map(str, masked)))
    only_a = [ident for ident in tracked_ids if any(
        record.ident == ident and record.status == 0xFF and record.sector == "A"
        for record in all_records) and not any(
        record.ident == ident and record.status == 0xFF and record.sector == "B"
        for record in all_records)]
    if only_a and parsed[1][0] == "active":
        lines.append("  Erasing A now would lose preference IDs: " +
                     ", ".join(map(str, only_a)))
    return "\n".join(lines)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("flash", type=Path, help="complete 512 KiB raw or HEX dump")
    args = parser.parse_args()
    try:
        print(inspect(load_flash_image(args.flash)))
    except (OSError, ValueError) as error:
        parser.exit(1, f"Preference inspection failed: {error}\n")
