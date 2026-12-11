"""Compare original and rebuilt splash drawing primitives in Thumb emulation."""

import hashlib
import struct

from compare_connector_layout import BUILT, ORIGINAL, ROOT, symbols
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_THUMB
from unicorn.arm_const import (UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0,
                               UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3,
                               UC_ARM_REG_SP)


def trace(original: bool, about: bool = False,
          version: bytes = b"0101043") -> dict[str, list[tuple]]:
    assert len(version) == 7
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
    uc.mem_map(0, 0x80000)
    uc.mem_write(0xE000, ORIGINAL if original else BUILT)
    uc.mem_map(0x1FFF8000, 0x10000)
    result: dict[str, list[tuple]] = {"rotation": [], "clear": [],
                                      "image": [], "text": []}
    if original:
        uc.mem_write(0x1FFF8000,
                     (ROOT / "recovered" / "initialized_ram.bin").read_bytes())
        uc.mem_write(0x1FFF8529, b"\x00")
        uc.mem_write(0x1FFF8544, b"\x02")
        uc.mem_write(0x1FFF8534, version + b"\0")
        addresses = {0x15C90: "rotation", 0x15FDE: "clear",
                     0x16378: "image", 0x169D8: "text"}
        start = 0x19DE0 if about else 0x18D00
    else:
        addresses = {symbols[name]: label for name, label in
                     (("ycs_lcd_set_rotation", "rotation"),
                      ("ycs_lcd_clear", "clear"),
                      ("ycs_lcd_blit_rgb565", "image"),
                      ("ycs_lcd_draw_gbk", "text"))}
        if about:
            uc.mem_write(symbols["current_page"], b"\x0a")
            uc.mem_write(symbols["rotation_choice"], b"\x02")
            # This direct-call harness does not execute Reset_Handler's .data
            # copy. Match the original harness's initialized version buffer.
            uc.mem_write(symbols["display_version"], version + b"\x00")
        start = symbols["ycs_menu_draw"] if about else symbols["ycs_menu_draw_splash"]
        addresses[symbols["ycs_battery_draw"]] = "battery"

    def reg(number: int) -> int:
        return uc.reg_read(number)

    def stack(offset: int = 0) -> int:
        return struct.unpack("<I", uc.mem_read(reg(UC_ARM_REG_SP) + offset, 4))[0]

    def c_string(pointer: int) -> bytes:
        return bytes(uc.mem_read(pointer, 100)).split(b"\0", 1)[0]

    def hook(_uc: Uc, pc: int, _size: int, _user: object) -> None:
        label = addresses.get(pc)
        if label is None:
            return
        x, y, third, fourth = (reg(n) for n in
                               (UC_ARM_REG_R0, UC_ARM_REG_R1,
                                UC_ARM_REG_R2, UC_ARM_REG_R3))
        if label == "battery":
            pass
        elif label == "rotation":
            result[label].append((x,))
        elif label == "clear":
            if original:
                result[label].append((x, y, third, fourth, stack()))
            else:
                result[label].append((0, 0, 240, 284, x))
        elif label == "image":
            data = bytes(uc.mem_read(stack(), third * fourth * 2))
            result[label].append((x, y, third, fourth,
                                  hashlib.sha256(data).hexdigest()))
        elif label == "text":
            if original:
                result[label].append((x, y, c_string(third), 16,
                                      fourth, stack()))
            else:
                result[label].append((x, y, c_string(third), fourth,
                                      stack(), stack(4)))
        uc.reg_write(UC_ARM_REG_PC, reg(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook)
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    uc.emu_start(start | 1, 0x70000, count=100000)
    assert reg(UC_ARM_REG_PC) == 0x70000
    return result


if __name__ == "__main__":
    old, new = trace(True), trace(False)
    assert old == new, (old, new)
    print("Original/rebuilt splash rotation, clear, image, and text matched")
    old, new = trace(True, True), trace(False, True)
    old.pop("rotation")  # Original caller sets menu rotation before 0x19DE0.
    new.pop("rotation")
    assert old == new, (old, new)
    print("Original/rebuilt About clear, image, and text matched")
    old, new = trace(True, True, b"0101044"), trace(False, True, b"0101044")
    old.pop("rotation")
    new.pop("rotation")
    assert old == new, (old, new)
    print("Original/rebuilt About dynamic version rendering matched")
