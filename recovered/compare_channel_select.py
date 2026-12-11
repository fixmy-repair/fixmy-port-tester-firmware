"""Compare the mux GPIO transition sequence against original 0x1C708.

Only compiled Thumb code runs. GPIO register access is intercepted.
"""

from compare_connector_layout import BUILT, ORIGINAL, symbols
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_THUMB
from unicorn.arm_const import (UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0,
                               UC_ARM_REG_R1, UC_ARM_REG_SP)


def events(original: bool, channel: int,
           mode_select: bool = False) -> list[tuple[str, int, int]]:
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
    uc.mem_map(0, 0x80000)
    uc.mem_write(0xE000, ORIGINAL if original else BUILT)
    uc.mem_map(0x1FFF8000, 0x10000)
    calls: list[tuple[str, int, int]] = []
    high = 0x12F94 if original else symbols["GPIO_SetPins"]
    low = 0x12E2C if original else symbols["GPIO_ResetPins"]

    def hook(_uc: Uc, pc: int, _size: int, _user: object) -> None:
        if pc == high:
            label = "high"
        elif pc == low:
            label = "low"
        else:
            return
        calls.append((label, uc.reg_read(UC_ARM_REG_R0),
                      uc.reg_read(UC_ARM_REG_R1)))
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook)
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    uc.reg_write(UC_ARM_REG_R0, channel)
    if mode_select:
        start = 0x1D114 if original else symbols["ycs_select_mode"]
    else:
        start = 0x1C708 if original else symbols["ycs_select_channel"]
    uc.emu_start(start | 1, 0x70000, count=10000)
    assert uc.reg_read(UC_ARM_REG_PC) == 0x70000
    return calls


if __name__ == "__main__":
    for channel in range(9):
        old = events(True, channel)
        new = events(False, channel)
        assert old == new, (channel, old, new)
    for mode in range(5):
        old = events(True, mode, True)
        new = events(False, mode, True)
        assert old == new, (mode, old, new)
    print("Original/rebuilt mux and mode GPIO sequences matched")
