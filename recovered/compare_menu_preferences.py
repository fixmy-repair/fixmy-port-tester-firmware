"""Compare original and rebuilt menu preference initialization offline.

Preference reads and writes are intercepted in both Thumb binaries, so no
flash or connected device is accessed.
"""

from compare_connector_layout import BUILT, ORIGINAL, ROOT, symbols
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_THUMB
from unicorn.arm_const import (UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0,
                               UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_SP)


def trace(original: bool, saved: dict[int, int]) -> tuple[tuple[int, ...], list[tuple[int, int]]]:
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
    uc.mem_map(0, 0x80000)
    uc.mem_write(0xE000, ORIGINAL if original else BUILT)
    uc.mem_map(0x1FFF8000, 0x10000)
    if original:
        uc.mem_write(0x1FFF8000,
                     (ROOT / "recovered" / "initialized_ram.bin").read_bytes())
        start, reader, writer = 0x13350, 0x128C0, 0x12928
    else:
        start = symbols["ycs_menu_init"]
        reader, writer = symbols["ycs_prefs_read_byte"], symbols["ycs_prefs_write_byte"]
    writes: list[tuple[int, int]] = []

    def hook(_uc: Uc, pc: int, _size: int, _user: object) -> None:
        if pc == reader:
            ident = uc.reg_read(UC_ARM_REG_R0)
            pointer = uc.reg_read(UC_ARM_REG_R1)
            if original:
                assert uc.reg_read(UC_ARM_REG_R2) == 1
            if ident in saved:
                uc.mem_write(pointer, bytes((saved[ident],)))
            uc.reg_write(UC_ARM_REG_R0,
                         (0 if ident in saved else 0xFFFFFFFF) if original else
                         (1 if ident in saved else 0))
        elif pc == writer:
            ident = uc.reg_read(UC_ARM_REG_R0)
            pointer = uc.reg_read(UC_ARM_REG_R1)
            value = uc.mem_read(pointer, 1)[0] if original else pointer & 0xFF
            if original:
                assert uc.reg_read(UC_ARM_REG_R2) == 1
            writes.append((ident, value))
            uc.reg_write(UC_ARM_REG_R0, 1)
        else:
            return
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook)
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    uc.emu_start(start | 1, 0x70000, count=100000)
    assert uc.reg_read(UC_ARM_REG_PC) == 0x70000
    if original:
        language = uc.mem_read(0x1FFF8540, 1)[0]
        shutdown = uc.mem_read(0x1FFF8542, 1)[0]
        home = uc.mem_read(0x1FFF8543, 1)[0]
        rotation = uc.mem_read(0x1FFF8544, 1)[0]
        # 0x18CB8 maps a missing/zero home ID to state 1 before drawing.
        return (language, shutdown, home or 1, rotation), writes
    language = uc.mem_read(symbols["language_choice"], 1)[0]
    shutdown_choice = uc.mem_read(symbols["shutdown_choice"], 1)[0]
    home_choice = uc.mem_read(symbols["home_choice"], 1)[0]
    rotation = uc.mem_read(symbols["rotation_choice"], 1)[0]
    page = uc.mem_read(symbols["current_page"], 1)[0]
    shutdown = (1, 5, 10, 0)[shutdown_choice]
    home = (1, 3)[home_choice]
    assert page == (2 if home == 3 else 0)
    return (language, shutdown, home, rotation), writes


if __name__ == "__main__":
    cases = {
        "empty": {},
        "factory defaults": {5: 0, 6: 0, 7: 1, 8: 2, 9: ord("Q")},
        "English monitor": {5: 1, 6: 5, 7: 3, 8: 1, 9: ord("Q")},
        "no marker": {5: 1, 6: 10, 7: 1, 8: 0},
        "wrong marker": {5: 1, 6: 1, 7: 3, 8: 0, 9: 0},
    }
    for label, saved in cases.items():
        old = trace(True, saved)
        new = trace(False, saved)
        assert old == new, (label, old, new)
        print(f"{label}: state={new[0]}, writes={new[1]}")
