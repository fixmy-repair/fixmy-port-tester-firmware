"""Check an offline HC32F460 application image's load layout.

This is a packaging check, not a device-safety or functional test. It does not
open a device. Flash backup and controlled hardware testing remain required.
"""

import argparse
from pathlib import Path
import re
import struct
import subprocess


APP_BASE = 0xE000
FLASH_END = 0x80000
ORIGINAL_STACK = 0x1FFFE438
RAM_BASE = 0x1FFF8000
STACK_RESERVE = 0xC00
VECTOR_BYTES = 160 * 4


def verify_direct_branches(elf_path: Path, objdump_path: Path,
                           image_end: int) -> int:
    """Reject statically resolved branches into flash outside this image.

    Indirect calls and data-derived pointers are outside this check's scope.
    """
    listing = subprocess.check_output(
        [str(objdump_path), "-d", str(elf_path)], text=True,
    )
    count = 0
    for match in re.finditer(
        r"\t(?:b[a-z]*(?:\.[a-z]+)?|cbz|cbnz)\s+([0-9a-f]+)\s+<",
        listing, re.IGNORECASE,
    ):
        target = int(match.group(1), 16)
        count += 1
        if not APP_BASE <= target < image_end:
            raise ValueError(f"direct branch targets outside image: 0x{target:05X}")
    if count == 0:
        raise ValueError("objdump found no direct branches to verify")
    return count


def verify_writable_sections(elf: bytes) -> int:
    """Bound allocated writable ELF sections below the reserved stack."""
    section_offset = struct.unpack_from("<I", elf, 32)[0]
    entry_size, entry_count = struct.unpack_from("<HH", elf, 46)
    if entry_size < 40 or entry_count == 0 or \
            section_offset + entry_size * entry_count > len(elf):
        raise ValueError("invalid ELF section-header table")
    high_water = RAM_BASE
    found = 0
    for index in range(entry_count):
        _, _, flags, address, _, size, _, _, _, _ = struct.unpack_from(
            "<10I", elf, section_offset + index * entry_size,
        )
        if flags & 3 != 3 or size == 0:
            continue
        found += 1
        if address < RAM_BASE or address + size > ORIGINAL_STACK - STACK_RESERVE:
            raise ValueError(f"writable section {index} overlaps reserved stack or leaves RAM")
        high_water = max(high_water, address + size)
    if found == 0:
        raise ValueError("ELF has no allocated writable sections")
    return high_water


def verify(elf_path: Path, bin_path: Path,
           objdump_path: Path | None = None) -> None:
    elf = elf_path.read_bytes()
    raw = bin_path.read_bytes()
    if len(elf) < 52 or elf[:6] != b"\x7fELF\x01\x01" or elf[6] != 1:
        raise ValueError("expected a little-endian ELF32 executable")
    if struct.unpack_from("<H", elf, 18)[0] != 40:
        raise ValueError("ELF target is not Arm")
    table_offset = struct.unpack_from("<I", elf, 28)[0]
    entry_size, entry_count = struct.unpack_from("<HH", elf, 42)
    if entry_size < 32 or entry_count == 0 or table_offset + entry_size * entry_count > len(elf):
        raise ValueError("invalid ELF program-header table")

    ranges = []
    for index in range(entry_count):
        fields = struct.unpack_from("<8I", elf, table_offset + index * entry_size)
        kind, file_offset, virtual, physical, file_size, memory_size, _, _ = fields
        if kind != 1 or file_size == 0:
            continue
        if file_size > memory_size or file_offset + file_size > len(elf):
            raise ValueError(f"invalid load segment {index}")
        if virtual < FLASH_END and virtual < APP_BASE:
            raise ValueError(f"load segment {index} has virtual address below app base")
        if physical < APP_BASE or physical + file_size > FLASH_END:
            raise ValueError(f"load segment {index} touches flash outside application region")
        if physical == APP_BASE and virtual != APP_BASE:
            raise ValueError("application vector segment must load at virtual 0xE000")
        ranges.append((physical, physical + file_size, file_offset))

    ranges.sort()
    if not ranges or ranges[0][0] != APP_BASE:
        raise ValueError("first loadable flash byte must be at 0xE000")
    position = APP_BASE
    for start, end, file_offset in ranges:
        if start != position:
            raise ValueError("loadable flash segments overlap or leave a gap")
        if raw[start - APP_BASE:end - APP_BASE] != elf[file_offset:file_offset + end - start]:
            raise ValueError(f"BIN differs from ELF load segment at 0x{start:05X}")
        position = end
    if len(raw) != position - APP_BASE or len(raw) < VECTOR_BYTES:
        raise ValueError("BIN length does not match the ELF flash load range")

    stack, reset = struct.unpack_from("<II", raw)
    if stack != ORIGINAL_STACK or reset & 1 == 0 or not APP_BASE <= (reset & ~1) < position:
        raise ValueError("application stack/reset vectors are invalid")
    if struct.unpack_from("<I", elf, 24)[0] != reset:
        raise ValueError("ELF entry point differs from reset vector")
    vectors = struct.unpack_from("<160I", raw)
    for index, address in enumerate(vectors[1:], 1):
        if address and (address & 1 == 0 or not APP_BASE <= (address & ~1) < position):
            raise ValueError(f"vector {index} points outside application")
    ram_end = verify_writable_sections(elf)
    branch_count = (verify_direct_branches(elf_path, objdump_path, position)
                    if objdump_path is not None else None)
    print(f"Flash image: 0x{APP_BASE:05X}-0x{position - 1:05X} ({len(raw)} bytes)")
    print(f"Stack 0x{stack:08X}; reset 0x{reset:08X}; {len(ranges)} load segments")
    print("No ELF load segment writes below application base")
    print(f"Writable RAM ends at 0x{ram_end:08X}; "
          f"{ORIGINAL_STACK - ram_end} bytes remain below the initial stack")
    if branch_count is not None:
        print(f"All {branch_count} direct branches stay inside the application image")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("elf", type=Path)
    parser.add_argument("bin", type=Path)
    parser.add_argument("--objdump", type=Path,
                        help="Arm objdump for direct branch target checks")
    args = parser.parse_args()
    try:
        verify(args.elf, args.bin, args.objdump)
    except (OSError, ValueError, subprocess.CalledProcessError) as error:
        parser.exit(1, f"Image preflight failed: {error}\n")
