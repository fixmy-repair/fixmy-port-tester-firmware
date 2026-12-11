"""Compare original and rebuilt I2C monitor register scaling as Thumb code."""

from compare_connector_layout import BUILT, ORIGINAL, ROOT, symbols
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_MCLASS, UC_MODE_THUMB
from unicorn.arm_const import (UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0,
                               UC_ARM_REG_S0, UC_ARM_REG_SP)

PATHS = {
    "bus": (0x14444, "ycs_power_bus_volts", 2),
    "current": (0x144B4, "ycs_power_current_amps", 4),
    "power": (0x14544, "ycs_power_watts", 3),
}
RAW_VALUES = (0, 1, 2, 5, 6, 10, 23, 96, 100, 190, 500, 960,
              1000, 1001, 1024, 3072, 3920, 4948, 65535)


def trace(original: bool, path: str, raw: int) -> int:
    old_start, new_name, register = PATHS[path]
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
    uc.mem_map(0, 0x80000)
    uc.mem_write(0xE000, ORIGINAL if original else BUILT)
    uc.mem_map(0x1FFF8000, 0x10000)
    if original:
        uc.mem_write(0x1FFF8000, (ROOT / "recovered" / "initialized_ram.bin").read_bytes())

        def stub(_uc: Uc, address: int, _size: int, _user: object) -> None:
            if address != 0x145E4:
                return
            assert uc.reg_read(UC_ARM_REG_R0) == register
            uc.reg_write(UC_ARM_REG_R0, raw)
            uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

        uc.hook_add(UC_HOOK_CODE, stub)
        start = old_start
    else:
        uc.reg_write(UC_ARM_REG_R0, raw)
        start = symbols[new_name]
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    try:
        uc.emu_start(start | 1, 0x70000, count=1000000)
    except Exception as error:
        raise RuntimeError(f"{path} raw={raw}, PC={uc.reg_read(UC_ARM_REG_PC):#x}") from error
    assert uc.reg_read(UC_ARM_REG_PC) == 0x70000
    return uc.reg_read(UC_ARM_REG_S0)


if __name__ == "__main__":
    for path in PATHS:
        for raw in RAW_VALUES:
            old, new = trace(True, path, raw), trace(False, path, raw)
            assert old == new, (path, raw, f"{old:08x}", f"{new:08x}")
        print(f"{path}: {len(RAW_VALUES)} raw register values match bit for bit")
    for raw in range(850, 1151):
        old = trace(True, "current", raw)
        new = trace(False, "current", raw)
        assert old == new, ("current", raw, f"{old:08x}", f"{new:08x}")
    print("current: 301 consecutive raw register values match bit for bit")
