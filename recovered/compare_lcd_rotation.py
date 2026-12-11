"""Compare original and rebuilt LCD rotation and address-window commands.

Intercepts the LCD command/data helpers in Thumb emulation. No panel or USB
device is accessed.
"""

from compare_connector_layout import BUILT, ORIGINAL, ROOT, symbols
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_THUMB
from unicorn.arm_const import (UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0,
                               UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3,
                               UC_ARM_REG_SP)


def trace(original: bool, rotation: int,
          window: tuple[int, int, int, int]) -> list[tuple[str, int]]:
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
    uc.mem_map(0, 0x80000)
    uc.mem_write(0xE000, ORIGINAL if original else BUILT)
    uc.mem_map(0x1FFF8000, 0x10000)
    if original:
        uc.mem_write(0x1FFF8000,
                     (ROOT / "recovered" / "initialized_ram.bin").read_bytes())
        rotate, address = 0x15C90, 0x1589C
        command, data8, data16 = 0x1650A, 0x164FE, 0x164EC
        stubs = {command, data8, data16}
    else:
        rotate, address = symbols["ycs_lcd_set_rotation"], symbols["ycs_lcd_set_window"]
        command, data8 = symbols["send_command"], symbols["send_byte"]
        data16 = -1
        stubs = {command, data8}
    events: list[tuple[str, int]] = []

    def hook(_uc: Uc, pc: int, _size: int, _user: object) -> None:
        if pc not in stubs:
            return
        value = uc.reg_read(UC_ARM_REG_R0)
        if pc == command:
            events.append(("command", value & 0xFF))
        elif pc == data8:
            events.append(("data", value & 0xFF))
        else:
            events.extend((("data", (value >> 8) & 0xFF),
                           ("data", value & 0xFF)))
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook)

    def call(start: int, args: tuple[int, ...]) -> None:
        uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
        uc.reg_write(UC_ARM_REG_LR, 0x70001)
        for reg, value in zip((UC_ARM_REG_R0, UC_ARM_REG_R1,
                               UC_ARM_REG_R2, UC_ARM_REG_R3), args):
            uc.reg_write(reg, value)
        uc.emu_start(start | 1, 0x70000, count=100000)
        assert uc.reg_read(UC_ARM_REG_PC) == 0x70000

    call(rotate, (rotation,))
    call(address, window)
    return events


if __name__ == "__main__":
    windows = ((0, 0, 239, 279), (17, 41, 42, 69),
               (200, 240, 239, 279), (0, 255, 1, 279))
    for rotation in (0, 1):
        for window in windows:
            old = trace(True, rotation, window)
            new = trace(False, rotation, window)
            assert old == new, (rotation, window, old, new)
        print(f"rotation {rotation}: {len(windows)} LCD address windows match")
