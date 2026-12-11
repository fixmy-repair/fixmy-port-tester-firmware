"""Compare exact connector voltage text from original and rebuilt Thumb code.

The original printf implementation needs its runtime locale to supply the
decimal separator. In this isolated emulation that byte is NUL, so only that
one separator is restored as '.' before comparing its otherwise emitted digits.
"""

import struct

from compare_connector_layout import BUILT, ORIGINAL, ROOT, symbols
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_MCLASS, UC_MODE_THUMB
from unicorn.arm_const import (UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0,
                               UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3,
                               UC_ARM_REG_S0, UC_ARM_REG_S1, UC_ARM_REG_S2,
                               UC_ARM_REG_SP)

SAMPLES_MV = (100.0, 100.5, 412.5, 666.666, 1234.567,
              1536.75, 2062.5, 2299.9)


def bits(value: float) -> int:
    return struct.unpack("<I", struct.pack("<f", value))[0]


def trace(original: bool, millivolts: float) -> tuple[bytes, int, int]:
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
    uc.mem_map(0, 0x80000)
    uc.mem_write(0xE000, ORIGINAL if original else BUILT)
    uc.mem_map(0x1FFF8000, 0x10000)
    if original:
        uc.mem_write(0x1FFF8000, (ROOT / "recovered" / "initialized_ram.bin").read_bytes())
        target = 0x163D4
        start = 0x154D4
    else:
        target = symbols["ycs_lcd_draw_text"]
        start = symbols["draw_result"]
    output: list[tuple[bytes, int, int]] = []

    def r(register: int) -> int:
        return uc.reg_read(register)

    def stack(offset: int = 0) -> int:
        return struct.unpack("<I", uc.mem_read(r(UC_ARM_REG_SP) + offset, 4))[0]

    def hook(_uc: Uc, address: int, _size: int, _data: object) -> None:
        if address != target:
            return
        data = bytes(uc.mem_read(r(UC_ARM_REG_R2), 20))
        label = data.split(b"\x00", 1)[0]
        if original and len(label) == 1 and data[2:5].isdigit():
            label = label + b"." + data[2:5]
        if original:
            output.append((label, r(UC_ARM_REG_R3), stack()))
        else:
            output.append((label, stack(), stack(4)))
        uc.reg_write(UC_ARM_REG_PC, r(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook)
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    uc.reg_write(UC_ARM_REG_R0, 20)
    uc.reg_write(UC_ARM_REG_R1, 30)
    uc.reg_write(UC_ARM_REG_S0, bits(millivolts))
    if original:
        uc.reg_write(UC_ARM_REG_S1, bits(2.3))
        uc.reg_write(UC_ARM_REG_S2, bits(0.1))
    else:
        uc.reg_write(UC_ARM_REG_R2, 1)  # OL_RED routing rule.
    try:
        uc.emu_start(start | 1, 0x70000, count=1000000)
    except Exception as error:
        raise RuntimeError(f"{millivolts}: stopped at {r(UC_ARM_REG_PC):#x}") from error
    assert r(UC_ARM_REG_PC) == 0x70000
    assert len(output) == 1, (millivolts, output)
    return output[0]


if __name__ == "__main__":
    for sample in SAMPLES_MV:
        old, new = trace(True, sample), trace(False, sample)
        assert old == new, (sample, old, new)
        print(f"{sample:g} mV: {new[0].decode('ascii')}")
