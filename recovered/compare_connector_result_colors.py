"""Compare connector voltage label and color decisions with original Thumb.

The original float routines execute in a Cortex-M emulator. Only the terminal
LCD and printf-formatting calls are intercepted; no hardware is accessed.
"""

import struct

from compare_connector_layout import BUILT, ORIGINAL, ROOT, symbols
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_MCLASS, UC_MODE_THUMB
from unicorn.arm_const import (UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0,
                               UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3,
                               UC_ARM_REG_S0, UC_ARM_REG_S1, UC_ARM_REG_S2,
                               UC_ARM_REG_SP)

RULES = {"lightning_green": (0x153C8, 0, 0.1),
         "red_overload": (0x154D4, 1, 0.1),
         "ground_sense": (0x155E0, 2, 0.4),
         "type_c_signal": (0x15258, 3, 0.1)}
SAMPLES_MV = (0.0, 50.0, 100.0, 200.0, 399.0, 400.0,
              1000.0, 2300.0, 2500.0, 9999.0, 10000.0)


def bits(value: float) -> int:
    return struct.unpack("<I", struct.pack("<f", value))[0]


def classify(label: bytes) -> bytes:
    if label.strip() in (b"OL", b"GND"):
        return label.strip()
    return b"NUM"


def trace(original: bool, rule: str, mv: float) -> tuple[bytes, int, int]:
    old_address, new_rule, low_threshold = RULES[rule]
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
    uc.mem_map(0, 0x80000)
    uc.mem_write(0xE000, ORIGINAL if original else BUILT)
    uc.mem_map(0x1FFF8000, 0x10000)
    if original:
        uc.mem_write(0x1FFF8000, (ROOT / "recovered" / "initialized_ram.bin").read_bytes())
        stubs = {0x163D4, 0xE4C8}
        start = old_address
    else:
        stubs = {symbols["ycs_lcd_draw_text"]}
        start = symbols["draw_result"]
    output: list[tuple[bytes, int, int]] = []

    def r(register: int) -> int:
        return uc.reg_read(register)

    def stack(offset: int = 0) -> int:
        return struct.unpack("<I", uc.mem_read(r(UC_ARM_REG_SP) + offset, 4))[0]

    def hook(_uc: Uc, address: int, _size: int, _data: object) -> None:
        if address not in stubs:
            return
        if original and address == 0xE4C8:
            uc.mem_write(r(UC_ARM_REG_R0), b"0.000\x00")
        else:
            pointer = r(UC_ARM_REG_R2)
            label = bytes(uc.mem_read(pointer, 32)).split(b"\x00", 1)[0]
            if original:
                output.append((classify(label), r(UC_ARM_REG_R3), stack()))
            else:
                output.append((classify(label), stack(), stack(4)))
        uc.reg_write(UC_ARM_REG_PC, r(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook)
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    uc.reg_write(UC_ARM_REG_R0, 20)
    uc.reg_write(UC_ARM_REG_R1, 30)
    uc.reg_write(UC_ARM_REG_S0, bits(mv))
    if original:
        uc.reg_write(UC_ARM_REG_S1, bits(2.3))
        uc.reg_write(UC_ARM_REG_S2, bits(low_threshold))
    else:
        uc.reg_write(UC_ARM_REG_R2, new_rule)
    try:
        uc.emu_start(start | 1, 0x70000, count=100000)
    except Exception as error:
        raise RuntimeError(f"{rule}/{mv}: stopped at {r(UC_ARM_REG_PC):#x}") from error
    assert r(UC_ARM_REG_PC) == 0x70000
    assert len(output) == 1, (rule, mv, output)
    return output[0]


if __name__ == "__main__":
    for name in RULES:
        for sample in SAMPLES_MV:
            old = trace(True, name, sample)
            new = trace(False, name, sample)
            assert old == new, (name, sample, old, new)
        print(f"{name}: {len(SAMPLES_MV)} voltage labels and colors match")
