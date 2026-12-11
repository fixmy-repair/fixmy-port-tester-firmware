"""Compare original and rebuilt on-chip temperature-sensor setup and reads."""

import struct

from compare_connector_layout import BUILT, ORIGINAL, ROOT, symbols
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_MCLASS, UC_MODE_THUMB
from unicorn.arm_const import (UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0,
                               UC_ARM_REG_R1, UC_ARM_REG_S0, UC_ARM_REG_SP)


def trace(original: bool) -> tuple[bytes, list[int]]:
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
    uc.mem_map(0, 0x80000)
    uc.mem_write(0xE000, ORIGINAL if original else BUILT)
    uc.mem_map(0x1FFF8000, 0x10000)
    if original:
        uc.mem_write(0x1FFF8000, (ROOT / "recovered" / "initialized_ram.bin").read_bytes())
        stubs = {0x12410, 0x168C8}
        start = 0x16AC8
        init = 0x168C8
        fcg = 0x12410
        lrc = -1
    else:
        stubs = {symbols[name] for name in ("FCG_Fcg3PeriphClockCmd",
                                             "OTS_Init", "CLK_LrcCmd")}
        start = symbols["ycs_temperature_init"]
        init = symbols["OTS_Init"]
        fcg = symbols["FCG_Fcg3PeriphClockCmd"]
        lrc = symbols["CLK_LrcCmd"]
    configs: list[bytes] = []
    clocks: list[int] = []

    def hook(_uc: Uc, address: int, _size: int, _user: object) -> None:
        if address not in stubs:
            return
        arg = uc.reg_read(UC_ARM_REG_R0)
        if address == init:
            configs.append(bytes(uc.mem_read(arg, 12)))
            uc.reg_write(UC_ARM_REG_R0, 0)
        elif address == fcg:
            clocks.append(arg)
        elif address == lrc:
            assert arg == 1
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook)
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    uc.emu_start(start | 1, 0x70000, count=100000)
    assert uc.reg_read(UC_ARM_REG_PC) == 0x70000
    assert len(configs) == 1
    return configs[0], clocks


def read_trace(original: bool, sample: float, success: bool) -> tuple[int, int]:
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
    uc.mem_map(0, 0x80000)
    uc.mem_write(0xE000, ORIGINAL if original else BUILT)
    uc.mem_map(0x1FFF8000, 0x10000)
    target = 0x1695C if original else symbols["OTS_Polling"]
    start = 0x133E4 if original else symbols["ycs_temperature_read"]
    output = 0x1FFF9000
    value = struct.pack("<f", sample)

    def hook(_uc: Uc, address: int, _size: int, _user: object) -> None:
        if address != target:
            return
        pointer = uc.reg_read(UC_ARM_REG_R0)
        assert uc.reg_read(UC_ARM_REG_R1) == 10000
        if success:
            uc.mem_write(pointer, value)
        uc.reg_write(UC_ARM_REG_R0, 0 if success else 0xFFFFFFF8)
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook)
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    if not original:
        uc.reg_write(UC_ARM_REG_R0, output)
    uc.emu_start(start | 1, 0x70000, count=100000)
    assert uc.reg_read(UC_ARM_REG_PC) == 0x70000
    bits = (uc.reg_read(UC_ARM_REG_S0) if original else
            struct.unpack("<I", uc.mem_read(output, 4))[0])
    status = 0 if original and success else -1 if original else uc.reg_read(UC_ARM_REG_R0)
    return bits, status


def calculate_trace(original: bool, dr1: int, dr2: int,
                    ecr: int, control: int) -> int:
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
    uc.mem_map(0, 0x80000)
    uc.mem_write(0xE000, ORIGINAL if original else BUILT)
    uc.mem_map(0x1FFF8000, 0x10000)
    uc.mem_map(0x4004A000, 0x1000)
    uc.mem_write(0x4004A400, struct.pack("<HHHH", control, dr1, dr2, ecr))
    if original:
        uc.mem_write(0x1FFF83AC, struct.pack("<f", 737272.75))
        uc.mem_write(0x1FFF83B0, struct.pack("<f", 27.55))
        start = 0x1681C
    else:
        uc.mem_write(symbols["m_f32SlopeK"], struct.pack("<f", 737272.75))
        uc.mem_write(symbols["m_f32OffsetM"], struct.pack("<f", 27.55))
        start = symbols["OTS_CalculateTemp"]
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    uc.emu_start(start | 1, 0x70000, count=100000)
    assert uc.reg_read(UC_ARM_REG_PC) == 0x70000
    return uc.reg_read(UC_ARM_REG_S0)


if __name__ == "__main__":
    old, old_clocks = trace(True)
    new, new_clocks = trace(False)
    assert old == new, (old.hex(), new.hex())
    assert old_clocks == new_clocks == [0x1000]
    print(f"OTS config and clock gate match: {old.hex()}")
    for sample, success in ((24.9, True), (-1.2, True), (36.0, False)):
        old_read = read_trace(True, sample, success)
        new_read = read_trace(False, sample, success)
        assert old_read[0] == new_read[0], (sample, success, old_read, new_read)
        assert new_read[1] == (0 if success else 0xFFFFFFFF)
        print(f"OTS read {sample:g}, success={success}: {new_read[0]:08x}")
    for registers in ((1004, 1000, 0, 8), (1000, 1000, 0, 8),
                      (1004, 1000, 0, 2), (1004, 1000, 10, 2),
                      (0, 1000, 0, 8)):
        old_bits = calculate_trace(True, *registers)
        new_bits = calculate_trace(False, *registers)
        assert old_bits == new_bits, (registers, old_bits, new_bits)
        print(f"OTS registers {registers}: {new_bits:08x}")
