"""Observe the stock sound callback without touching physical hardware."""

from __future__ import annotations

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "firmware"))
from emulate_probe import ProbeEmulator, STOCK_UI
from unicorn import UC_HOOK_MEM_WRITE


def main() -> None:
    probe = ProbeEmulator()
    probe.uc.mem_map(0x40000000, 0x60000)
    writes: list[tuple[int, int, int]] = []

    def record(uc, access, address, size, value, user_data) -> None:
        if address in (0x40053818, 0x4005381a, 0x1fff84f8,
                       0x1fff84fa):
            writes.append((address, size, value))

    probe.uc.hook_add(UC_HOOK_MEM_WRITE, record)
    selectors = {address: STOCK_UI.pop(address)
                 for address in (0xb614, 0xb678)}
    try:
        for enabled in (0, 1):
            probe.uc.mem_write(0x1fff84fa, bytes((enabled,)))
            probe.uc.mem_write(0x1fff84f8, b"\x00\x00")
            for tick in range(12):
                writes.clear()
                probe.call(0xd198)
                levels = [("PB4 set" if address == 0x4005381a else
                           "PB4 reset") for address, _, value in writes
                          if address in (0x40053818, 0x4005381a) and
                          value & 0x10]
                counter = int.from_bytes(
                    probe.uc.mem_read(0x1fff84f8, 2), "little")
                print(f"enabled={enabled} tick={tick + 1:02d} "
                      f"counter={counter:02d} writes={levels}")
    finally:
        STOCK_UI.update(selectors)

    timer = ProbeEmulator()
    timer.uc.mem_map(0x40000000, 0x60000)
    timer.uc.mem_write(0x40048000, (0xffffffff).to_bytes(4, "little"))
    timer.uc.mem_write(0x40048008, (0xffffffff).to_bytes(4, "little"))
    timer.uc.mem_write(0x40051074, (0x1ff).to_bytes(4, "little"))
    timer_writes: list[tuple[int, int, int]] = []

    def record_timer(uc, access, address, size, value, user_data) -> None:
        if 0x40000000 <= address < 0x60000000 or \
                0xe000e000 <= address < 0xe0010000:
            timer_writes.append((address, size, value))

    timer.uc.hook_add(UC_HOOK_MEM_WRITE, record_timer)
    timer.call(0xfb74, max_instructions=100000)
    print("stock sound timer setup:")
    for address, size, value in timer_writes:
        print(f"  0x{address:08x} {size} 0x{value:0{size * 2}x}")


if __name__ == "__main__":
    main()
