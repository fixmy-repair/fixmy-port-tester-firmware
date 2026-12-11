"""Execute original and rebuilt monitor telemetry conversion offline."""

import struct

from compare_connector_layout import BUILT, ORIGINAL, ROOT, symbols
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_MCLASS, UC_MODE_THUMB
from unicorn.arm_const import (UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0,
                               UC_ARM_REG_R1, UC_ARM_REG_SP)

SAMPLES = ((0.0, 0.0), (4.951, 0.172), (4.948, 0.174),
           (0.4125, 0.1725), (36.1, 6.81), (5.0, 0.00005))


def trace(original: bool, bus: float, current: float, *, page: int = 3,
          enabled: bool = True, ticks: int = 10) -> tuple[bytes | None, int]:
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
    uc.mem_map(0, 0x80000)
    uc.mem_write(0xE000, ORIGINAL if original else BUILT)
    uc.mem_map(0x1FFF8000, 0x10000)
    if original:
        uc.mem_write(0x1FFF8000, (ROOT / "recovered" / "initialized_ram.bin").read_bytes())
        base = 0x1FFF8528
        uc.mem_write(base + 1, bytes((page,)))
        uc.mem_write(base + 0x24, struct.pack("<f", bus))
        uc.mem_write(base + 0x28, struct.pack("<f", current))
        uc.mem_write(base + 0x30, bytes((int(enabled),)))
        uc.mem_write(base + 0x34, struct.pack("<I", ticks))
        target = 0x1D21C
        start = 0x17AFC
    else:
        uc.mem_write(symbols["ycs_probe_bus_v"], struct.pack("<f", bus))
        uc.mem_write(symbols["ycs_probe_current_a"], struct.pack("<f", current))
        target = symbols["ycs_usb_send"]
        start = symbols["send_monitor_sample"]
    sent: list[bytes] = []

    def hook(_uc: Uc, address: int, _size: int, _user: object) -> None:
        if address != target:
            return
        first = uc.reg_read(UC_ARM_REG_R0)
        second = uc.reg_read(UC_ARM_REG_R1)
        if original:
            assert first == 8
            sent.append(bytes(uc.mem_read(second, first)))
        else:
            frame = bytes(uc.mem_read(first, second))
            assert frame[:7] == bytes.fromhex("da080004050000")
            assert frame[7] == _xor(frame[8:])
            sent.append(frame[8:])
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook)
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    try:
        uc.emu_start(start | 1, 0x70000, count=100000)
    except Exception as error:
        raise RuntimeError(f"bus={bus}, current={current}, PC={uc.reg_read(UC_ARM_REG_PC):#x}") from error
    assert uc.reg_read(UC_ARM_REG_PC) == 0x70000
    expect_send = not original or (ticks > 9 and enabled and page == 3)
    assert len(sent) == int(expect_send), (page, enabled, ticks, sent)
    counter = struct.unpack("<I", uc.mem_read(0x1FFF8528 + 0x34, 4))[0] if original else 0
    return sent[0] if sent else None, counter


def _xor(data: bytes) -> int:
    result = 0
    for value in data:
        result ^= value
    return result


if __name__ == "__main__":
    for bus, current in SAMPLES:
        old, old_count = trace(True, bus, current)
        new, _ = trace(False, bus, current)
        assert old == new, (bus, current, old.hex(), new.hex())
        assert old_count == 0
        print(f"{bus:g} V, {current:g} A: {new.hex()}")
    for options, expected_count in (
        ({"enabled": False}, 0), ({"page": 2}, 0), ({"ticks": 9}, 9),
    ):
        payload, counter = trace(True, 4.948, 0.174, **options)
        assert payload is None and counter == expected_count, (options, counter)
    print("Original telemetry enable, page, and ten-tick gates matched")
