"""Observe stock battery classification with seeded ADC and GPIO samples."""

from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "firmware"))
from emulate_probe import ProbeEmulator, UC_ARM_REG_LR, UC_ARM_REG_PC
from unicorn import UC_HOOK_CODE


def main() -> None:
    probe = ProbeEmulator()
    probe.uc.mem_map(0x40053000, 0x2000)

    def skip_display(uc, address, size, user_data) -> None:
        if address in (0xaf90, 0xf750):
            uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    probe.uc.hook_add(UC_HOOK_CODE, skip_display)
    for charging in (False, True):
        # PB10 is active low in the stock charging detector at 0x1077C.
        probe.uc.mem_write(0x40053810, struct.pack("<H",
                                                    0 if charging else 0x400))
        for voltage in (3.0, 3.2, 3.45, 3.7, 3.95, 4.2):
            probe.uc.mem_write(0x1fff852c + 12,
                               struct.pack("<f", voltage / 2.0))
            probe.uc.mem_write(0x1fff8488, struct.pack("<f", voltage))
            probe.uc.mem_write(0x1fff8484, b"\x00")
            probe.uc.mem_write(0x1fff8485, b"\x00")
            probe.call(0xf9e8)
            filtered = struct.unpack("<f", probe.uc.mem_read(0x1fff8488, 4))[0]
            level = probe.uc.mem_read(0x1fff8484, 1)[0]
            print(f"charging={charging} volts={voltage:.2f} "
                  f"filtered={filtered:.3f} level={level}")


if __name__ == "__main__":
    main()
