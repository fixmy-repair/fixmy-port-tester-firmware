"""Compare original and rebuilt Supply Monitor drawing calls offline.

The original application and rebuilt Thumb binary are emulated separately.
Only LCD-facing calls are recorded; this never communicates with the device.
"""

from collections import Counter
from pathlib import Path
import re
import struct
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "build" / "tools"))
from unicorn import (Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_MCLASS,
                     UC_MODE_THUMB)  # noqa: E402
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


def trace(original: bool, language: int) -> dict[str, list[tuple]]:
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
    uc.mem_map(0, 0x80000)
    uc.mem_write(0xE000, ORIGINAL if original else BUILT)
    uc.mem_map(0x1FFF8000, 0x10000)
    result: dict[str, list[tuple]] = {
        "fills": [], "outlines": [], "lines": [], "text": [],
        "icons": [], "han": [],
    }
    if original:
        uc.mem_write(0x1FFF8000, (ROOT / "recovered" / "initialized_ram.bin").read_bytes())
        uc.mem_write(0x1FFF8540, bytes((language,)))
        stubs = {0x12F94, 0x156EC, 0x15CE4, 0x15DAC, 0x15FDE,
                 0x161E4, 0x16378, 0x163D4, 0x169D8, 0xE4C8}
        start = 0x1905C
    else:
        stubs = {symbols[name] for name in (
            "ycs_signal_path_set_monitor", "ycs_lcd_clear",
            "ycs_lcd_fill_rect", "ycs_lcd_draw_text", "ycs_lcd_draw_gbk",
            "ycs_lcd_draw_han",
            "ycs_lcd_blit_rgb565",
        )}
        start = symbols["ycs_monitor_draw_base"]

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
            if address == 0xE4C8:
                uc.mem_write(x, b"0.000\x00")
            if address == 0x15FDE:
                result["fills"].append((x, y, third - 1, fourth - 1, stack()))
            elif address == 0x15DAC:
                result["outlines"].append((x, y, third, fourth, stack()))
            elif address == 0x15CE4:
                result["lines"].append((x, y, third, fourth, stack()))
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
            elif address in (symbols["ycs_lcd_draw_text"],
                             symbols["ycs_lcd_draw_gbk"]):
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
    if not original:
        uc.reg_write(UC_ARM_REG_R0, 1 if language == 0 else 0)
    stop = 0x70000
    try:
        uc.emu_start(start | 1, stop, count=100000)
    except Exception as error:
        raise RuntimeError(f"emulation stopped at {r(UC_ARM_REG_PC):#x}") from error
    assert r(UC_ARM_REG_PC) == stop
    return result


def compare(language: int) -> None:
    old = trace(True, language)
    new = trace(False, language)
    # Main colored bands and clear; the other rebuilt fills form outlines.
    old_bands = [item for item in old["fills"] if item[4] != 0xFFFF]
    new_bands = [item for item in new["fills"] if item[4] != 0xFFFF]
    assert Counter(old_bands) == Counter(new_bands), (old_bands, new_bands)
    expected_edges = []
    for x0, y0, x1, y1, color in old["outlines"]:
        expected_edges.extend(((x0, y0, x1, y0, color),
                               (x0, y1, x1, y1, color),
                               (x0, y0, x0, y1, color),
                               (x1, y0, x1, y1, color)))
    expected_edges.extend(old["lines"])
    new_edges = [item for item in new["fills"] if item[4] == 0xFFFF]
    assert Counter(expected_edges) == Counter(new_edges), (
        language, "outlines", expected_edges, new_edges)
    assert old["text"] == new["text"], (language, "text", old["text"], new["text"])
    for key in ("icons", "han"):
        assert Counter(old[key]) == Counter(new[key]), (language, key, old[key], new[key])
    print(f"language={language}: monitor geometry, labels and numeric positions match")


if __name__ == "__main__":
    for lang in (0, 1):
        compare(lang)
