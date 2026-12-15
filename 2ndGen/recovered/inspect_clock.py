"""Trace stock clock initialization with PLL-ready status mocked in Unicorn."""

from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "firmware"))
from emulate_probe import ProbeEmulator
from unicorn import UC_HOOK_MEM_WRITE


def main() -> None:
    emulator = ProbeEmulator()
    emulator.uc.mem_map(0x40000000, 0x60000)
    # Hardware raises oscillator/PLL ready flags asynchronously. The stock
    # application waits on these flags; this seed is an offline stand-in.
    emulator.uc.mem_write(0x4005403c, struct.pack("<I", 0xffffffff))
    writes: list[tuple[int, int, int]] = []

    def record(uc, access, address, size, value, user_data) -> None:
        if 0x40000000 <= address < 0x40060000:
            writes.append((address, size, value))

    emulator.uc.hook_add(UC_HOOK_MEM_WRITE, record)
    try:
        emulator.call(0xc700, max_instructions=100000)
    except Exception as error:
        print(f"Clock init stopped: {error}")
    print(f"{len(writes)} peripheral writes")
    for address, size, value in writes[-120:]:
        print(f"0x{address:08x} {size} 0x{value:0{size * 2}x}")


if __name__ == "__main__":
    main()
