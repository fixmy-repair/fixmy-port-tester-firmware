"""Compare each original menu event against the rebuilt state machine offline."""

import struct

from compare_connector_layout import BUILT, ORIGINAL, ROOT, symbols
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_THUMB
from unicorn.arm_const import (UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0,
                               UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_SP)


RAM = (ROOT / "recovered" / "initialized_ram.bin").read_bytes()
HANDLERS = {n: struct.unpack_from("<I", RAM, 0x64 + n * 8 + 4)[0] & ~1
            for n in range(1, 34)}
DRAW = {struct.unpack_from("<I", RAM, 0x174 + n * 8 + 4)[0] & ~1
        for n in range(1, 34)}
DRAW.update((0x156EC, 0x15C90, 0x197A4, 0x19FF4, 0x1A6A4, 0x1ABAC,
             0x1B2A0, 0x1B7E8, 0x1BD0C, 0x18CB8))


def decode(state):
    if state <= 3:
        return state - 1, 0
    for first, last, page in ((4, 8, 3), (9, 12, 4), (13, 17, 5),
                              (18, 21, 6), (22, 26, 7), (27, 29, 8),
                              (31, 33, 9)):
        if first <= state <= last:
            return page, state - first
    if state == 30:
        return 10, 0
    raise ValueError(state)


def encode(page, selected):
    if page <= 2:
        return page + 1
    if page == 11:
        return 34  # New HDMI page has no state in the original 34-entry table.
    if page == 12:
        return 36  # New update confirmation page.
    if page == 13:
        return 37  # New USB Monitor page.
    if page == 3:
        return 35 if selected == 4 else 8 if selected == 5 else 4 + selected
    return {3: 4, 4: 9, 5: 13, 6: 18, 7: 22, 8: 27,
            9: 31, 10: 30}[page] + selected


def run(original, state, event):
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
    uc.mem_map(0, 0x80000)
    uc.mem_write(0xE000, ORIGINAL if original else BUILT)
    uc.mem_map(0x1FFF8000, 0x10000)
    writes = []
    trace = []
    if original:
        uc.mem_write(0x1FFF8000, RAM)
        uc.mem_write(0x1FFF8529, bytes((state,)))
        uc.mem_write(0x1FFF8540, b"\x01")  # English.
        uc.mem_write(0x1FFF8542, b"\x00")  # Never.
        uc.mem_write(0x1FFF8543, b"\x01")  # Type-C home.
        uc.mem_write(0x1FFF8544, b"\x02")  # Auto rotation.
        start = HANDLERS[state]
        stop_draw = DRAW
        writer = 0x12928
    else:
        page, selected = decode(state)
        for name, value in (("current_page", page), ("selected", selected),
                            ("language_choice", 1), ("shutdown_choice", 3),
                            ("home_choice", 0), ("rotation_choice", 2)):
            uc.mem_write(symbols[name], bytes((value,)))
        start = symbols["ycs_menu_handle"]
        stop_draw = {symbols["draw_page"]}
        writer = symbols["ycs_prefs_write_byte"]

    def hook(_uc, pc, _size, _user):
        trace.append(pc)
        if pc == writer:
            ident = uc.reg_read(UC_ARM_REG_R0)
            arg = uc.reg_read(UC_ARM_REG_R1)
            value = uc.mem_read(arg, 1)[0] if original else arg & 0xff
            if original:
                assert uc.reg_read(UC_ARM_REG_R2) == 1
            writes.append((ident, value))
            uc.reg_write(UC_ARM_REG_R0, 1)
        elif pc not in stop_draw:
            return
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook)
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    uc.reg_write(UC_ARM_REG_R0, event)
    try:
        uc.emu_start(start | 1, 0x70000, count=100000)
    except Exception as exc:
        raise AssertionError((original, state, event,
                              [hex(x) for x in trace[-20:]])) from exc
    assert uc.reg_read(UC_ARM_REG_PC) == 0x70000
    if original:
        next_state = uc.mem_read(0x1FFF8529, 1)[0]
        settings = tuple(uc.mem_read(a, 1)[0] for a in
                         (0x1FFF8540, 0x1FFF8542, 0x1FFF8543, 0x1FFF8544))
    else:
        next_state = encode(uc.mem_read(symbols["current_page"], 1)[0],
                            uc.mem_read(symbols["selected"], 1)[0])
        choices = tuple(uc.mem_read(symbols[x], 1)[0] for x in
                        ("language_choice", "shutdown_choice",
                         "home_choice", "rotation_choice"))
        settings = (choices[0], (1, 5, 10, 0)[choices[1]],
                    (1, 3)[choices[2]], choices[3])
    return next_state, settings, writes


if __name__ == "__main__":
    mismatches = []
    for state in range(1, 34):
        for event in (1, 3, 4):
            old = run(True, state, event)
            new = run(False, state, event)
            if (state, event) in ((1, 3), (2, 4)):
                # The added HDMI page sits between Type-C and Lightning.
                assert new[0] == 34 and new[1:] == old[1:], (state, event, new)
                continue
            if (state, event) == (3, 3):
                # The new USB Monitor follows the original Supply Monitor.
                assert new[0] == 37 and new[1:] == old[1:], (state, event, new)
                continue
            if (state, event) in ((7, 3), (8, 3), (8, 1)):
                # The fifth Settings row is Update Mode; Back moved one slot.
                expected = 36 if event == 1 else 35 if state == 7 else 8
                assert new[0] == expected, (state, event, new)
                assert new[1:] == old[1:], (state, event, old, new)
                continue
            if old != new:
                mismatches.append((state, event, old, new))
    if mismatches:
        for mismatch in mismatches:
            print(mismatch)
        raise AssertionError(f"{len(mismatches)} menu event mismatches")
    print("93 original/rebuilt transitions matched; 6 enter added pages")
