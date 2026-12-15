"""Trace stock timer-4 scheduler tick setup in Unicorn, without hardware."""

from __future__ import annotations

import sys
import struct
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "firmware"))
from emulate_probe import ProbeEmulator
from unicorn import UC_HOOK_MEM_WRITE


def main() -> None:
    emulator = ProbeEmulator()
    emulator.uc.mem_map(0x40000000, 0x60000)
    emulator.uc.mem_write(0x40048008, struct.pack("<I", 0xffffffff))
    emulator.uc.mem_write(0x4005105c, struct.pack("<I", 0x1ff))
    writes: list[tuple[int, int, int]] = []

    def record(uc, access, address, size, value, user_data) -> None:
        if (0x40000000 <= address < 0x40060000 or
                0x200199c4 <= address < 0x20019a00 or
                0xE000E000 <= address < 0xE0010000):
            writes.append((address, size, value))

    emulator.uc.hook_add(UC_HOOK_MEM_WRITE, record)
    emulator.call(0x10044)
    print("Stock timer setup writes (address width value):")
    for address, size, value in writes:
        print(f"0x{address:08x} {size} 0x{value:0{size * 2}x}")


if __name__ == "__main__":
    main()
