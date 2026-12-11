"""Compare original monitor mode/hold decisions with the linked replacement.

The I2C sample, LCD draw, and GPIO selector are intercepted. Both firmware
images execute only in Thumb emulation; no connected hardware is touched.
"""

import struct

from compare_connector_layout import BUILT, ORIGINAL, ROOT, symbols
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_MCLASS, UC_MODE_THUMB
from unicorn.arm_const import (UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0,
                               UC_ARM_REG_S0, UC_ARM_REG_S1, UC_ARM_REG_SP)


def f32bits(value: float) -> int:
    return struct.unpack("<I", struct.pack("<f", value))[0]


def trace(original: bool, flags: tuple[int, int, int], bus: float,
          current: float) -> tuple[tuple[int, int, int], list[int]]:
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
    uc.mem_map(0, 0x80000)
    uc.mem_write(0xE000, ORIGINAL if original else BUILT)
    uc.mem_map(0x1FFF8000, 0x10000)
    uc.mem_map(0xE000E000, 0x2000)
    uc.mem_write(0xE000ED88, (0x00F00000).to_bytes(4, "little"))
    calls: list[int] = []
    if original:
        uc.mem_write(0x1FFF8000,
                     (ROOT / "recovered" / "initialized_ram.bin").read_bytes())
        for address, value in zip((0x1FFF83A2, 0x1FFF83A0, 0x1FFF83A1), flags):
            uc.mem_write(address, bytes((value,)))
        for offset in (0x14, 0x20):
            uc.mem_write(0x1FFF8528 + offset, (51).to_bytes(4, "little"))
        start = 0x13404
        selector = 0x1D114
        samples = {0x14444: bus, 0x144B4: current, 0x14544: 0.0}
        ignored = {0x112AC, 0x16E64}
    else:
        for name, value in zip(("monitor_mode", "voltage_hold", "current_hold"), flags):
            uc.mem_write(symbols[name], bytes((value,)))
        selector = symbols["ycs_select_mode"]
        samples = {}
        ignored = set()

    def hook(_uc: Uc, pc: int, _size: int, _user: object) -> None:
        if pc == selector:
            calls.append(uc.reg_read(UC_ARM_REG_R0))
        elif pc in samples:
            uc.reg_write(UC_ARM_REG_S0, f32bits(samples[pc]))
        elif pc not in ignored:
            return
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook)

    def call(address: int) -> None:
        uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
        uc.reg_write(UC_ARM_REG_LR, 0x70001)
        uc.emu_start(address | 1, 0x70000, count=100000)
        assert uc.reg_read(UC_ARM_REG_PC) == 0x70000

    if original:
        call(start)
        values = tuple(uc.mem_read(address, 1)[0] for address in
                       (0x1FFF83A2, 0x1FFF83A0, 0x1FFF83A1))
    else:
        call(symbols["ycs_monitor_mode_before_sample"])
        uc.reg_write(UC_ARM_REG_S0, f32bits(bus))
        uc.reg_write(UC_ARM_REG_S1, f32bits(current))
        call(symbols["ycs_monitor_mode_after_sample"])
        values = tuple(uc.mem_read(symbols[name], 1)[0] for name in
                       ("monitor_mode", "voltage_hold", "current_hold"))
    return values, calls


if __name__ == "__main__":
    cases = (
        ((0, 0, 0), 4.951, 0.172),
        ((1, 0, 0), 7.0, 0.2),
        ((1, 1, 0), 5.0, 0.05),
        ((0, 0, 0), 5.0, 1.2),
        ((1, 0, 1), 5.0, 0.2),
        ((1, 0, 1), 5.0, 0.1),
        ((1, 0, 1), 4.951, 0.172),
        ((0, 0, 0), 6.0, 1.0),
    )
    for flags, bus, current in cases:
        old, new = trace(True, flags, bus, current), trace(False, flags, bus, current)
        assert old == new, (flags, bus, current, old, new)
        print(f"start={flags}, bus={bus:g}, current={current:g}: {new}")
