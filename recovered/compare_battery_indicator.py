"""Compare original and rebuilt battery pixels at thresholds and charging frames."""

import re
import struct

from compare_connector_layout import BUILT, ORIGINAL, ROOT, names, symbols
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_THUMB
from unicorn.arm_const import (UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0,
                               UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3,
                               UC_ARM_REG_SP)

LEVELS = (0x8F4, 0x8F5, 0x963, 0x964, 0x9C4, 0x9C5,
          0xA24, 0xA25, 0xA39, 0xA3A)


def trace(original: bool, samples: tuple[int, ...], charging: bool) -> list[dict]:
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
    uc.mem_map(0, 0x80000)
    uc.mem_write(0xE000, ORIGINAL if original else BUILT)
    uc.mem_map(0x1FFF8000, 0x10000)
    if original:
        uc.mem_write(0x1FFF8000, (ROOT / "recovered" / "initialized_ram.bin").read_bytes())
        uc.mem_write(0x1FFF8529, b"\x04")  # Settings: suppress warning overlay.
        stubs = {0x130BC, 0x12DA8, 0x15D90, 0x15FDE}
        start = 0x18958
    else:
        frame = re.search(r"^([0-9a-f]+) [dD] charging_frame\.0$", names, re.MULTILINE)
        assert frame
        uc.mem_write(int(frame.group(1), 16), b"\x01")
        stubs = {symbols[name] for name in ("ycs_adc_try_read", "GPIO_ReadInputPins",
                                             "ycs_lcd_fill_rect")}
        start = symbols["ycs_battery_refresh"]
    rendered: list[dict] = []
    pixels: dict[tuple[int, int], int] = {}
    sample = 0

    def r(reg: int) -> int:
        return uc.reg_read(reg)

    def paint(x1: int, y1: int, x2: int, y2: int, color: int) -> None:
        for y in range(y1, y2):
            for x in range(x1, x2):
                pixels[x, y] = color

    def hook(_uc: Uc, address: int, _size: int, _user: object) -> None:
        if address not in stubs:
            return
        if original:
            if address == 0x130BC:
                assert r(UC_ARM_REG_R0) == 5
                uc.reg_write(UC_ARM_REG_R0, sample)
            elif address == 0x12DA8:
                assert (r(UC_ARM_REG_R0), r(UC_ARM_REG_R1)) == (0, 0x200)
                uc.reg_write(UC_ARM_REG_R0, int(charging))
            elif address == 0x15D90:
                paint(r(UC_ARM_REG_R0), r(UC_ARM_REG_R1),
                      r(UC_ARM_REG_R0) + 1, r(UC_ARM_REG_R1) + 1,
                      r(UC_ARM_REG_R2))
            elif address == 0x15FDE:
                color = struct.unpack("<I", uc.mem_read(r(UC_ARM_REG_SP), 4))[0]
                paint(r(UC_ARM_REG_R0), r(UC_ARM_REG_R1),
                      r(UC_ARM_REG_R2), r(UC_ARM_REG_R3), color)
        else:
            if address == symbols["ycs_adc_try_read"]:
                assert r(UC_ARM_REG_R0) == 5
                uc.mem_write(r(UC_ARM_REG_R1), struct.pack("<H", sample))
                uc.reg_write(UC_ARM_REG_R0, 1)
            elif address == symbols["GPIO_ReadInputPins"]:
                assert (r(UC_ARM_REG_R0), r(UC_ARM_REG_R1)) == (0, 0x200)
                uc.reg_write(UC_ARM_REG_R0, int(charging))
            elif address == symbols["ycs_lcd_fill_rect"]:
                color = struct.unpack("<I", uc.mem_read(r(UC_ARM_REG_SP), 4))[0]
                paint(r(UC_ARM_REG_R0), r(UC_ARM_REG_R1),
                      r(UC_ARM_REG_R0) + r(UC_ARM_REG_R2),
                      r(UC_ARM_REG_R1) + r(UC_ARM_REG_R3), color)
        uc.reg_write(UC_ARM_REG_PC, r(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook)
    for sample in samples:
        pixels = {}
        if original:
            uc.mem_write(0x1FFF852A, b"\x01")  # Refresh tick flag.
        uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
        uc.reg_write(UC_ARM_REG_LR, 0x70001)
        if not original:
            uc.reg_write(UC_ARM_REG_R0, 0)  # Non-home page avoids warning.
            uc.reg_write(UC_ARM_REG_R1, 1)  # Draw indicator.
        try:
            uc.emu_start(start | 1, 0x70000, count=100000)
        except Exception as error:
            raise RuntimeError(f"sample={sample:#x}, PC={r(UC_ARM_REG_PC):#x}") from error
        assert r(UC_ARM_REG_PC) == 0x70000
        rendered.append(pixels)
    return rendered


if __name__ == "__main__":
    for level in LEVELS:
        old = trace(True, (level,), False)[0]
        new = trace(False, (level,), False)[0]
        assert old == new, (hex(level), set(old.items()) ^ set(new.items()))
        print(f"battery ADC {level:#x}: {sum(c != 0 for c in old.values())} lit pixels match")
    samples = (0xA20,) * 6
    old = trace(True, samples, True)
    new = trace(False, samples, True)
    for index, (left, right) in enumerate(zip(old, new), 1):
        assert left == right, (index, set(left.items()) ^ set(right.items()))
    print("six charging animation frames match")
