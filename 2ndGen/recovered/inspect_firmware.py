"""Static inventory of the supplied second-generation stock image."""

from __future__ import annotations

import re
import struct
from pathlib import Path

from capstone import Cs, CS_ARCH_ARM, CS_MODE_LITTLE_ENDIAN, CS_MODE_THUMB


IMAGE = Path(__file__).resolve().parents[1] / "升级固件" / "USBFIX_V0.4.6.bin"
FLASH_BASE = 0x5000


def main() -> None:
    data = IMAGE.read_bytes()[:-16]
    print("vector table (first 32 entries)")
    for index in range(32):
        value = struct.unpack_from("<I", data, index * 4)[0]
        print(f"{index:2d} {FLASH_BASE + index * 4:05x} -> {value:08x}")

    reset = struct.unpack_from("<I", data, 4)[0] & ~1
    decoder = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_LITTLE_ENDIAN)
    print(f"\nreset handler @ {reset:05x}")
    offset = reset - FLASH_BASE
    for instruction in decoder.disasm(data[offset : offset + 128], reset):
        print(f"{instruction.address:05x} {instruction.mnemonic:8} {instruction.op_str}")

    print("\napplication strings")
    for match in re.finditer(rb"[ -~]{5,}", data):
        value = match.group().decode("ascii")
        if match.start() >= 0x8900:
            print(f"{match.start():05x} {value}")


if __name__ == "__main__":
    main()
