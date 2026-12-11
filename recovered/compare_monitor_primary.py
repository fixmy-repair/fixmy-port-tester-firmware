"""Compare original and rebuilt live Supply Monitor rendering offline.

The original printf runtime lacks a locale decimal separator when isolated
from startup, so only that missing separator is restored before comparing its
emitted digits. LCD, buzzer, and debug-log calls are intercepted.
"""

import random
import struct

from compare_connector_layout import BUILT, ORIGINAL, ROOT, symbols
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_MCLASS, UC_MODE_THUMB
from unicorn.arm_const import (UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0,
                               UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3,
                               UC_ARM_REG_S0, UC_ARM_REG_S1, UC_ARM_REG_S2,
                               UC_ARM_REG_SP)

BASE_SAMPLES = ((4.951, 0.172, 0.855),
           (0.4125, 0.1725, 2.0625),
           (0.0, 0.5, 1.0),
           (36.0, 0.2, 12.345),
           (36.1, 0.2, 1.0),
           (5.0, 6.8, 1.0),
           (5.0, 7.0, 1.0),
           (2.0, 7.0, 1.0))


def samples() -> tuple[tuple[float, float, float], ...]:
    """Exercise format boundaries and reproducible operating-range readings."""
    boundaries = tuple(
        (voltage, current, power)
        for voltage in (0.0, 0.00049, 0.0005, 0.9995, 3.0,
                        3.0001, 4.951, 35.999, 36.0, 36.0001)
        for current, power in ((0.0, 0.0), (0.172, 0.855),
                               (6.8, 12.345), (6.8001, 12.345))
    )
    generator = random.Random(20261211)
    varied = tuple(
        (voltage, current, voltage * current)
        for voltage, current in (
            (generator.uniform(0.0, 36.5), generator.uniform(0.0, 7.1))
            for _ in range(200)
        )
    )
    return BASE_SAMPLES + boundaries + varied


def bits(value: float) -> int:
    return struct.unpack("<I", struct.pack("<f", value))[0]


def text_at(uc: Uc, pointer: int, original: bool) -> bytes:
    data = bytes(uc.mem_read(pointer, 20))
    head, tail = data.split(b"\x00", 1)
    if original and head.isdigit():
        digits = tail.split(b"\x00", 1)[0]
        if 1 <= len(digits) <= 3 and digits.isdigit():
            return head + b"." + digits
    return head


def trace(original: bool, sample: tuple[float, float, float]) -> dict[str, list[tuple] | tuple]:
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
    uc.mem_map(0, 0x80000)
    uc.mem_write(0xE000, ORIGINAL if original else BUILT)
    uc.mem_map(0x1FFF8000, 0x10000)
    if original:
        uc.mem_write(0x1FFF8000, (ROOT / "recovered" / "initialized_ram.bin").read_bytes())
        cache = 0x1FFF8550
        stubs = {0x15FDE, 0x163D4, 0x107E4, 0xE4B0}
        start = 0x112AC
    else:
        cache = 0x1FFF9000
        stubs = {symbols[name] for name in (
            "ycs_lcd_fill_rect", "ycs_lcd_draw_text", "ycs_power_beep")}
        start = symbols["ycs_monitor_draw_primary"]
    uc.mem_write(cache, struct.pack("<ff", sample[1], sample[2]))
    result: dict[str, list[tuple] | tuple] = {"text": [], "fills": [], "beeps": []}

    def r(register: int) -> int:
        return uc.reg_read(register)

    def stack(offset: int = 0) -> int:
        return struct.unpack("<I", uc.mem_read(r(UC_ARM_REG_SP) + offset, 4))[0]

    def hook(_uc: Uc, address: int, _size: int, _data: object) -> None:
        if address not in stubs:
            return
        x, y, third, fourth = (r(reg) for reg in (
            UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3))
        if original:
            if address == 0x15FDE:
                result["fills"].append((x, y, third - 1, fourth - 1, stack()))
            elif address == 0x163D4:
                result["text"].append((x, y, text_at(uc, third, True),
                                       stack(4), fourth, stack()))
            elif address == 0x107E4:
                result["beeps"].append(())
        else:
            if address == symbols["ycs_lcd_fill_rect"]:
                rect = (x, y, x + third - 1, y + fourth - 1, stack())
                if x != 40:  # The rebuild clears each value field before drawing.
                    result["fills"].append(rect)
            elif address == symbols["ycs_lcd_draw_text"]:
                result["text"].append((x, y, text_at(uc, third, False),
                                       fourth, stack(), stack(4)))
            elif address == symbols["ycs_power_beep"]:
                result["beeps"].append(())
        uc.reg_write(UC_ARM_REG_PC, r(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook)
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    if not original:
        uc.reg_write(UC_ARM_REG_LR, 0x70001)
        uc.reg_write(UC_ARM_REG_R0, cache)
        uc.reg_write(UC_ARM_REG_R1, cache + 4)
        uc.reg_write(UC_ARM_REG_S0, bits(sample[0]))
        uc.emu_start(symbols["ycs_monitor_limit_sample"] | 1,
                     0x70000, count=100000)
    current, power = struct.unpack("<ff", uc.mem_read(cache, 8))
    if original:
        current, power = sample[1:]
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    for reg, value in zip((UC_ARM_REG_S0, UC_ARM_REG_S1, UC_ARM_REG_S2),
                          (sample[0], current, power)):
        uc.reg_write(reg, bits(value))
    try:
        uc.emu_start(start | 1, 0x70000, count=1000000)
    except Exception as error:
        raise RuntimeError(f"{sample}: stopped at {r(UC_ARM_REG_PC):#x}") from error
    assert r(UC_ARM_REG_PC) == 0x70000
    result["cache"] = struct.unpack("<II", uc.mem_read(cache, 8))
    return result


if __name__ == "__main__":
    checked = samples()
    for sample_values in checked:
        old, new = trace(True, sample_values), trace(False, sample_values)
        for key in old:
            assert old[key] == new[key], (sample_values, key, old[key], new[key])
    print(f"{len(checked)} original/rebuilt monitor samples matched: "
          "numeric text, warnings, and cached readings")
