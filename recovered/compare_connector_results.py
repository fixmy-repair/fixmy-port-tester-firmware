"""Compare original and rebuilt connector result routing in Thumb code.

Unique synthetic readings make every measured slot identifiable. Display and
formatting helpers are intercepted; this never connects to the Tail Plug.
"""

from collections import Counter
import struct

from compare_connector_layout import BUILT, ORIGINAL, ROOT, symbols
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_MCLASS, UC_MODE_THUMB
from unicorn.arm_const import (UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0,
                               UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3,
                               UC_ARM_REG_S0, UC_ARM_REG_SP)

PAGES = {
    "type_c": (0x1C314, "ycs_connectors_draw_type_c_results", 0x1FFF8560, 19),
    "lightning": (0x18F18, "ycs_connectors_draw_lightning_results", 0x1FFF85C0, 7),
}
OLD_RULES = {0x153C8: 0, 0x154D4: 1, 0x155E0: 2, 0x15258: 3}


def trace(original: bool, page: str, case: str) -> dict[str, list[tuple]]:
    old_start, new_name, old_data, count = PAGES[page]
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
    uc.mem_map(0, 0x80000)
    uc.mem_write(0xE000, ORIGINAL if original else BUILT)
    uc.mem_map(0x1FFF8000, 0x10000)
    values = [float(i * 100 + 1) for i in range(count)]
    if page == "type_c" and case == "boundary":
        values[3] = 3.0
    packed = struct.pack("<" + "f" * count, *values)
    data_address = old_data if original else 0x1FFF9000
    uc.mem_write(data_address, packed)
    if original:
        uc.mem_write(0x1FFF8000, (ROOT / "recovered" / "initialized_ram.bin").read_bytes())
        uc.mem_write(data_address, packed)
        stubs = set(OLD_RULES) | {0x163D4}
        start = old_start
    else:
        stubs = {symbols["draw_result"], symbols["ycs_lcd_draw_text"]}
        start = symbols[new_name]
    result: dict[str, list[tuple]] = {"readings": [], "fixed": []}

    def r(register: int) -> int:
        return uc.reg_read(register)

    def stack(offset: int = 0) -> int:
        return struct.unpack("<I", uc.mem_read(r(UC_ARM_REG_SP) + offset, 4))[0]

    def c_string(pointer: int) -> bytes:
        return bytes(uc.mem_read(pointer, 32)).split(b"\x00", 1)[0]

    def hook(_uc: Uc, address: int, _size: int, _data: object) -> None:
        if address not in stubs:
            return
        x, y, third, fourth = (r(reg) for reg in (
            UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3))
        if original:
            if address in OLD_RULES:
                result["readings"].append((x, y, r(UC_ARM_REG_S0),
                                           OLD_RULES[address]))
            else:
                result["fixed"].append((x, y, c_string(third), stack(4),
                                        fourth, stack()))
        else:
            if address == symbols["draw_result"]:
                result["readings"].append((x, y, r(UC_ARM_REG_S0), third))
            else:
                result["fixed"].append((x, y, c_string(third), fourth,
                                        stack(), stack(4)))
        uc.reg_write(UC_ARM_REG_PC, r(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook)
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    for _ in range(2 if case == "repeat" else 1):
        uc.reg_write(UC_ARM_REG_LR, 0x70001)
        if not original:
            uc.reg_write(UC_ARM_REG_R0, data_address)
        try:
            uc.emu_start(start | 1, 0x70000, count=100000)
        except Exception as error:
            raise RuntimeError(f"{page}: stopped at {r(UC_ARM_REG_PC):#x}") from error
        assert r(UC_ARM_REG_PC) == 0x70000
    return result


if __name__ == "__main__":
    for page_name in PAGES:
        for case_name in ("above", "boundary", "repeat") if page_name == "type_c" else ("above",):
            old = trace(True, page_name, case_name)
            new = trace(False, page_name, case_name)
            for category in old:
                assert Counter(old[category]) == Counter(new[category]), (
                    page_name, case_name, category, old[category], new[category])
            print(f"{page_name}/{case_name}: result slots, rules, positions and fixed labels match")
