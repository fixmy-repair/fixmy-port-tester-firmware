"""Compare original and reconstructed auxiliary Supply Monitor fields offline."""

import struct

from compare_connector_layout import BUILT, ORIGINAL, ROOT, symbols
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_MCLASS, UC_MODE_THUMB
from unicorn.arm_const import (UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0,
                               UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3,
                               UC_ARM_REG_S0, UC_ARM_REG_SP)

SAMPLES = (
    (0.0, (3389, 3402, 496, 496), 24.0),
    (3.0, (3389, 3402, 496, 496), 0.0),
    (3.001, (3389, 3402, 496, 496), 24.9),
    (4.951, (3389, 3402, 496, 496), 24.9),
    (5.0, (0, 1, 512, 4095), -1.2),
    (5.0, (1024, 3072, 1024, 3072), 0.0),
)


def bits(value: float) -> int:
    return struct.unpack("<I", struct.pack("<f", value))[0]


def trace(original: bool, bus: float, values: tuple[int, ...], temp: float) -> dict:
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
    uc.mem_map(0, 0x80000)
    uc.mem_write(0xE000, ORIGINAL if original else BUILT)
    uc.mem_map(0x1FFF8000, 0x10000)
    if original:
        uc.mem_write(0x1FFF8000, (ROOT / "recovered" / "initialized_ram.bin").read_bytes())
        uc.mem_write(0x1FFF854C, struct.pack("<f", bus))
        stubs = {0x130BC, 0x133E4, 0x163D4}
        start = 0x16E64
    else:
        uc.mem_write(symbols["ycs_probe_bus_v"], struct.pack("<f", bus))
        stubs = {symbols["ycs_lcd_fill_rect"], symbols["ycs_lcd_draw_text"],
                 symbols["ycs_adc_read"]}
    result = {"text": [], "reads": []}

    def r(reg: int) -> int:
        return uc.reg_read(reg)

    def stack(offset: int = 0) -> int:
        return struct.unpack("<I", uc.mem_read(r(UC_ARM_REG_SP) + offset, 4))[0]

    def label(pointer: int) -> bytes:
        data = bytes(uc.mem_read(pointer, 12))
        head = data.split(b"\0", 1)[0]
        if original and len(head) == 1 and head.isdigit() and data[2:4].isdigit():
            return head + b"." + data[2:5].split(b"\0", 1)[0]
        return head

    def hook(_uc: Uc, address: int, _size: int, _user: object) -> None:
        if address not in stubs:
            return
        if original:
            if address == 0x130BC:
                channel = r(UC_ARM_REG_R0)
                result["reads"].append(channel)
                uc.reg_write(UC_ARM_REG_R0, values[channel - 10])
            elif address == 0x133E4:
                uc.reg_write(UC_ARM_REG_S0, bits(temp))
            elif address == 0x163D4:
                result["text"].append((r(UC_ARM_REG_R0), r(UC_ARM_REG_R1),
                                       label(r(UC_ARM_REG_R2)),
                                       r(UC_ARM_REG_R3), stack(), stack(4)))
        else:
            if address == symbols["ycs_adc_read"]:
                channel = r(UC_ARM_REG_R0)
                result["reads"].append(channel)
                uc.reg_write(UC_ARM_REG_R0, values[channel - 10])
            elif address == symbols["ycs_lcd_draw_text"]:
                result["text"].append((r(UC_ARM_REG_R0), r(UC_ARM_REG_R1),
                                       label(r(UC_ARM_REG_R2)),
                                       stack(), stack(4), r(UC_ARM_REG_R3)))
        uc.reg_write(UC_ARM_REG_PC, r(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook)

    def call(address: int, *args: int) -> None:
        uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
        uc.reg_write(UC_ARM_REG_LR, 0x70001)
        for reg, value in zip((UC_ARM_REG_R0, UC_ARM_REG_R1,
                               UC_ARM_REG_R2, UC_ARM_REG_R3), args):
            uc.reg_write(reg, value)
        try:
            uc.emu_start(address | 1, 0x70000, count=1000000)
        except Exception as error:
            raise RuntimeError(f"bus={bus}, PC={r(UC_ARM_REG_PC):#x}") from error
        assert r(UC_ARM_REG_PC) == 0x70000

    if original:
        call(start)
    else:
        call(symbols["draw_monitor_aux"], 1, int(temp) & 0xFFFFFFFF)
    return result


if __name__ == "__main__":
    for bus, values, temp in SAMPLES:
        old, new = trace(True, bus, values, temp), trace(False, bus, values, temp)
        assert old["text"] == new["text"], (bus, values, temp, old, new)
        assert old["reads"] == new["reads"], (bus, values, temp, old, new)
        print(f"bus={bus:g}, raw={values}, temp={temp:g}: {old['text']}")
    for raw in range(0, 4096, 16):
        values = (raw,) * 4
        old, new = trace(True, 5.0, values, 0.0), trace(False, 5.0, values, 0.0)
        assert old["text"] == new["text"], (raw, old, new)
        assert old["reads"] == new["reads"], (raw, old, new)
    print("256 ADC raw values: auxiliary display text matches")
