"""Trace stock PB1/PB2 latch GPIO setup without powering a tester."""

from __future__ import annotations

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "firmware"))
from emulate_probe import (
    ProbeEmulator, STOCK_UI, UC_ARM_REG_LR, UC_ARM_REG_PC,
    UC_ARM_REG_SP,
)
from unicorn import UC_HOOK_CODE, UC_HOOK_MEM_WRITE


def main() -> None:
    emulator = ProbeEmulator()
    emulator.uc.mem_map(0x40053000, 0x2000)
    writes: list[tuple[int, int, int]] = []

    def record(uc, access, address, size, value, user_data) -> None:
        if 0x40053000 <= address < 0x40055000:
            writes.append((address, size, value))

    emulator.uc.hook_add(UC_HOOK_MEM_WRITE, record)
    selectors = {address: STOCK_UI.pop(address)
                 for address in (0xb614, 0xb678)}
    try:
        for name, address in (("PB1 latch init", 0xf7e4),
                              ("PB1/PB2 running level", 0xf7d0)):
            writes.clear()
            emulator.call(address)
            print(name)
            for register, size, value in writes:
                print(f"  0x{register:08x} {size} 0x{value:0{size * 2}x}")
    finally:
        STOCK_UI.update(selectors)

    # Re-run the early main path, suppressing clock work and stopping before
    # task setup. This reveals the PA0 input configuration in context.
    early = ProbeEmulator()
    early.uc.mem_map(0x40053000, 0x2000)
    early.uc.hook_add(UC_HOOK_MEM_WRITE, record)
    reached = []

    def skip_and_stop(uc, address, size, user_data) -> None:
        if address == 0xc700:
            uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))
        elif address == 0xfc6c:
            reached.append(True)
            uc.emu_stop()

    early.uc.hook_add(UC_HOOK_CODE, skip_and_stop)
    writes.clear()
    early.uc.reg_write(UC_ARM_REG_SP, 0x2001c3f0)
    early.uc.reg_write(UC_ARM_REG_LR, 0x30001)
    selectors = {address: STOCK_UI.pop(address)
                 for address in (0xb614, 0xb678)}
    try:
        early.uc.emu_start(0xf6b5, 0, count=30000)
    finally:
        STOCK_UI.update(selectors)
    print("Early main GPIO (through task-init entry):", bool(reached))
    for register, size, value in writes:
        print(f"  0x{register:08x} {size} 0x{value:0{size * 2}x}")


if __name__ == "__main__":
    main()
