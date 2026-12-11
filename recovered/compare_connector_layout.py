"""Trace Type-C and Lightning base drawing in original and rebuilt Thumb code.

LCD calls are intercepted; neither binary is run on the device.
"""

from collections import Counter
from pathlib import Path
import re
import struct
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "build" / "tools"))
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_THUMB  # noqa: E402
from unicorn.arm_const import (  # noqa: E402
    UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_R1,
    UC_ARM_REG_R2, UC_ARM_REG_R3, UC_ARM_REG_SP,
)

TOOL = Path(r"C:\Program Files (x86)\GNU Arm Embedded Toolchain\10 2021.10\bin")
ORIGINAL = (ROOT / "resources" / "Tail-YCS.bin").read_bytes()
BUILT = (ROOT / "build" / "firmware" / "prototype.bin").read_bytes()
names = subprocess.check_output(
    [str(TOOL / "arm-none-eabi-nm.exe"), str(ROOT / "build" / "firmware" / "prototype.elf")],
    text=True,
)
symbols = {
    name: int(address, 16)
    for address, name in re.findall(r"^([0-9a-f]+) [TtDdBb] (\w+)$", names, re.MULTILINE)
}
PAGES = {"type_c": (0x1C1BC, "ycs_connectors_draw_type_c"),
         "lightning": (0x18DE0, "ycs_connectors_draw_lightning")}


def trace(original: bool, page: str) -> dict[str, list[tuple]]:
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
    uc.mem_map(0, 0x80000)
    uc.mem_write(0xE000, ORIGINAL if original else BUILT)
    uc.mem_map(0x1FFF8000, 0x10000)
    result: dict[str, list[tuple]] = {"fills": [], "text": [], "icons": [], "han": []}
    if original:
        uc.mem_write(0x1FFF8000, (ROOT / "recovered" / "initialized_ram.bin").read_bytes())
        stubs = {0x12E2C, 0xF9FC, 0x156EC, 0x15FDE, 0x16378,
                 0x163D4, 0x161E4, 0x169D8}
        start = PAGES[page][0]
    else:
        stubs = {symbols[name] for name in (
            "ycs_signal_path_set_monitor", "ycs_lcd_clear",
            "ycs_lcd_fill_rect", "ycs_lcd_draw_text", "ycs_lcd_draw_han",
            "ycs_lcd_blit_rgb565", "ycs_battery_draw",
        )}
        start = symbols[PAGES[page][1]]

    def r(register: int) -> int:
        return uc.reg_read(register)

    def stack(offset: int = 0) -> int:
        return struct.unpack("<I", uc.mem_read(r(UC_ARM_REG_SP) + offset, 4))[0]

    def c_string(pointer: int) -> bytes:
        return bytes(uc.mem_read(pointer, 100)).split(b"\x00", 1)[0]

    def hook(_uc: Uc, address: int, _size: int, _data: object) -> None:
        if address not in stubs:
            return
        x, y, third, fourth = (r(reg) for reg in (
            UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3))
        if original:
            if address == 0x15FDE:
                result["fills"].append((x, y, third - 1, fourth - 1, stack()))
            elif address in (0x163D4, 0x169D8):
                result["text"].append((x, y, c_string(third),
                                       16 if address == 0x169D8 else stack(4),
                                       fourth, stack()))
            elif address == 0x16378:
                result["icons"].append((x, y, third, fourth))
            elif address == 0x161E4:
                result["han"].append((x, y, bytes(uc.mem_read(third, 2)),
                                      16, fourth, stack()))
        else:
            if address == symbols["ycs_lcd_clear"]:
                result["fills"].append((0, 0, 239, 283, x))
            elif address == symbols["ycs_lcd_fill_rect"]:
                result["fills"].append((x, y, x + third - 1, y + fourth - 1, stack()))
            elif address == symbols["ycs_lcd_draw_text"]:
                result["text"].append((x, y, c_string(third), fourth,
                                       stack(), stack(4)))
            elif address == symbols["ycs_lcd_draw_han"]:
                result["han"].append((x, y, bytes((third, fourth)),
                                      stack(), stack(4), stack(8)))
            elif address == symbols["ycs_lcd_blit_rgb565"]:
                result["icons"].append((x, y, third, fourth))
        uc.reg_write(UC_ARM_REG_PC, r(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook)
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    try:
        uc.emu_start(start | 1, 0x70000, count=100000)
    except Exception as error:
        raise RuntimeError(f"{page}: stopped at {r(UC_ARM_REG_PC):#x}") from error
    assert r(UC_ARM_REG_PC) == 0x70000
    return result


if __name__ == "__main__":
    for page_name in PAGES:
        original_trace = trace(True, page_name)
        rebuilt_trace = trace(False, page_name)
        for category in original_trace:
            if Counter(original_trace[category]) != Counter(rebuilt_trace[category]):
                print(page_name, category, "original", original_trace[category])
                print(page_name, category, "rebuilt ", rebuilt_trace[category])
                raise AssertionError(f"{page_name} {category} differs")
        print(f"{page_name}: base geometry and labels match")
