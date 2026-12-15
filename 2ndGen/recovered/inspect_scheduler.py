"""Decode stock task records from the firmware's compressed RAM image.

The stock decompressor is executed in Unicorn; no tester or serial port is used.
"""

from __future__ import annotations

import struct
import sys
from pathlib import Path


sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "firmware"))
from emulate_probe import ProbeEmulator


TABLE = 0x1FFF8098
RAM_START, RAM_END = 0x1FFF8000, 0x1FFF8520
APP_START, APP_END = 0x5000, 0x15364


def word(emulator: ProbeEmulator, address: int) -> int:
    return struct.unpack("<I", emulator.uc.mem_read(address, 4))[0]


def main() -> None:
    emulator = ProbeEmulator()
    emulator.call(0x59EE, r0=0x152C8, r1=RAM_START, r2=0x520)
    print("slot task_record enabled delay period init_callback poll_callback")
    for slot in range(7):
        record = word(emulator, TABLE + slot * 4)
        if not RAM_START <= record < RAM_END - 20:
            raise ValueError(f"task {slot} record is outside initialized RAM")
        enabled, delay = emulator.uc.mem_read(record, 2)
        period = word(emulator, record + 8)
        init_callback = word(emulator, record + 12)
        poll_callback = word(emulator, record + 16)
        if not (APP_START <= (init_callback & ~1) < APP_END and
                APP_START <= (poll_callback & ~1) < APP_END and
                init_callback & 1 and poll_callback & 1):
            raise ValueError(f"task {slot} callback is outside the application")
        print(f"{slot:4} 0x{record:08x} {enabled:7} {delay:5} "
              f"{period:6} 0x{init_callback & ~1:05x} "
              f"0x{poll_callback & ~1:05x}")


if __name__ == "__main__":
    main()
