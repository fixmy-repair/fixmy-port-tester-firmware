"""Compare original and rebuilt TimerA ISR counters and power-off calls."""

from compare_connector_layout import BUILT, ORIGINAL, ROOT, symbols
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_THUMB
from unicorn.arm_const import (UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0,
                               UC_ARM_REG_R1, UC_ARM_REG_SP)


def u32(uc: Uc, address: int) -> int:
    return int.from_bytes(uc.mem_read(address, 4), "little")


def put32(uc: Uc, address: int, value: int) -> None:
    uc.mem_write(address, value.to_bytes(4, "little"))


def trace(original: bool, minutes: int, refresh: int, inactive: int,
          mode: int, monitor: int, telemetry: int) -> tuple[tuple[int, ...],
                                                              list[tuple[int, int]]]:
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
    uc.mem_map(0, 0x80000)
    uc.mem_write(0xE000, ORIGINAL if original else BUILT)
    uc.mem_map(0x1FFF8000, 0x10000)
    timer_calls: list[tuple[int, int]] = []
    poweroff = []
    if original:
        uc.mem_write(0x1FFF8000,
                     (ROOT / "recovered" / "initialized_ram.bin").read_bytes())
        base = 0x1FFF8528
        for offset, value in ((4, refresh), (8, inactive), (0x14, mode),
                              (0x20, monitor), (0x34, telemetry)):
            put32(uc, base + offset, value)
        uc.mem_write(base + 0x1A, bytes((minutes,)))
        start = 0x1CC40
        clear = 0x1C914
        off = 0x172BC
    else:
        for name, value, width in (("refresh_ticks", refresh, 1),
                                   ("inactivity_ticks", inactive, 4),
                                   ("mode_ticks", mode, 4),
                                   ("monitor_ticks", monitor, 4),
                                   ("telemetry_ticks", telemetry, 4),
                                   ("shutdown_minutes", minutes, 1)):
            uc.mem_write(symbols[name], value.to_bytes(width, "little"))
        start = symbols["ycs_timer_irq"]
        clear = symbols["TMRA_ClearStatus"]
        off = symbols["ycs_power_off"]

    def hook(_uc: Uc, pc: int, _size: int, _user: object) -> None:
        if pc == clear:
            timer_calls.append((uc.reg_read(UC_ARM_REG_R0),
                                uc.reg_read(UC_ARM_REG_R1)))
        elif pc == off:
            poweroff.append(1)
        else:
            return
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook)
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    uc.emu_start(start | 1, 0x70000, count=100000)
    assert uc.reg_read(UC_ARM_REG_PC) == 0x70000
    if original:
        values = tuple(u32(uc, base + offset) for offset in
                       (4, 8, 0x14, 0x20, 0x34))
        flags = (uc.mem_read(base + 2, 1)[0], int(bool(poweroff)))
    else:
        values = (uc.mem_read(symbols["refresh_ticks"], 1)[0],
                  *(u32(uc, symbols[name]) for name in
                    ("inactivity_ticks", "mode_ticks", "monitor_ticks",
                     "telemetry_ticks")))
        flags = (uc.mem_read(symbols["refresh_ready"], 1)[0],
                 int(bool(poweroff)))
    return values + flags, timer_calls


if __name__ == "__main__":
    cases = ((0, 0, 0, 0, 0, 0), (1, 48, 2998, 49, 50, 9),
             (1, 49, 2999, 50, 51, 9), (1, 50, 3000, 10000, 99, 10),
             (5, 49, 14999, 10001, 200, 200),
             (10, 49, 29999, 0, 0, 0),
             (0, 49, 999999, 10000, 51, 9))
    for case in cases:
        old, new = trace(True, *case), trace(False, *case)
        assert old == new, (case, old, new)
    print("Seven original/rebuilt timer ISR counter and shutdown cases matched")
