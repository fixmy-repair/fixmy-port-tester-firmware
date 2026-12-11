"""Check the offline image gate rejects branches into unstaged old flash."""

from pathlib import Path
import struct
from unittest.mock import patch

from verify_image import ORIGINAL_STACK, verify_direct_branches, verify_writable_sections

listing = """\
   10000: f7ff fffe \tbl 10000 <safe>
   10004: f7ff fffe \tbl 34000 <old_firmware>
"""
with patch("verify_image.subprocess.check_output", return_value=listing):
    try:
        verify_direct_branches(Path("unused.elf"), Path("objdump"), 0x3249C)
    except ValueError as error:
        assert "0x34000" in str(error)
    else:
        raise AssertionError("branch outside the replacement image was accepted")

with patch("verify_image.subprocess.check_output",
           return_value=listing.splitlines(keepends=True)[0]):
    assert verify_direct_branches(Path("unused.elf"), Path("objdump"),
                                  0x3249C) == 1

print("Image gate rejects a direct branch into leftover original flash")

elf = bytearray(Path("build/firmware/prototype.elf").read_bytes())
section_offset = struct.unpack_from("<I", elf, 32)[0]
entry_size, entry_count = struct.unpack_from("<HH", elf, 46)
for index in range(entry_count):
    header = section_offset + index * entry_size
    kind, flags = struct.unpack_from("<II", elf, header + 4)
    if kind == 8 and flags & 3 == 3:  # The allocated writable .bss section.
        struct.pack_into("<I", elf, header + 12, ORIGINAL_STACK - 4)
        break
else:
    raise AssertionError("prototype ELF has no .bss section")
try:
    verify_writable_sections(elf)
except ValueError as error:
    assert "reserved stack" in str(error)
else:
    raise AssertionError("BSS overlap with the reserved stack was accepted")

print("Image gate rejects a writable section overlapping the reserved stack")
