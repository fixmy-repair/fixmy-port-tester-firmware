"""Compare original and rebuilt menu draw coordinates in Thumb code.

Only the LCD-facing primitives are intercepted. This reads local binaries and
does not connect to or program the device.
"""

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


PAGES = {
    "settings": (0x197A4, 4, 3),
    "display": (0x1BD0C, 9, 4),
    "shutdown": (0x1ABAC, 13, 5),
    "rotation": (0x1B7E8, 18, 6),
    "home": (0x1B2A0, 22, 7),
    "language": (0x19FF4, 27, 8),
    "reset": (0x1A6A4, 31, 9),
}


def trace(original: bool, page: str, language: int) -> dict[str, list[tuple[int, ...]]]:
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
    uc.mem_map(0, 0x80000)
    uc.mem_write(0xE000, ORIGINAL if original else BUILT)
    uc.mem_map(0x1FFF8000, 0x10000)
    result: dict[str, list[tuple[int, ...]]] = {
        "rows": [], "icons": [], "text": [], "titles": [], "dots": [],
    }
    if original:
        uc.mem_write(0x1FFF8000, (ROOT / "recovered" / "initialized_ram.bin").read_bytes())
        uc.mem_write(0x1FFF8540, bytes((language,)))
        uc.mem_write(0x1FFF8529, bytes((PAGES[page][1],)))
        uc.mem_write(0x1FFF8542, b"\x00")  # Never.
        uc.mem_write(0x1FFF8543, b"\x01")  # TailDetec.
        uc.mem_write(0x1FFF8544, b"\x02")  # Auto rotation.
        stubs = {0x156EC, 0x15DAC, 0x15D90, 0x15EDA, 0x15FDE,
                 0x16378, 0x169D8, 0x162A0, 0x163D4}
        start = PAGES[page][0]
    else:
        stubs = {symbols[name] for name in (
            "ycs_lcd_clear", "ycs_lcd_fill_rect", "ycs_lcd_blit_rgb565",
            "ycs_lcd_draw_gbk", "ycs_lcd_draw_menu_arrows",
            "ycs_lcd_set_rotation", "ycs_battery_draw",
        )}
        start = symbols["ycs_settings_draw"] if page == "settings" else symbols["ycs_menu_draw"]
        uc.mem_write(symbols["current_page"], bytes((PAGES[page][2],)))
        uc.mem_write(symbols["language_choice"], bytes((language,)))
        # This helper starts at a menu renderer, bypassing Reset_Handler's
        # initialized-data copy. Supply the saved values used above.
        uc.mem_write(symbols["shutdown_choice"], b"\x03")  # Never.
        uc.mem_write(symbols["rotation_choice"], b"\x02")  # Auto.
        uc.mem_write(symbols["home_choice"], b"\x00")  # TailDetec.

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
            if address == 0x15FDE and stack() == 0x1107:
                result["rows"].append((x, y, third, fourth, stack()))
            elif address == 0x15D90 and third == 0x07E0:
                result["dots"].append((x, y))
            elif address == 0x16378:
                result["icons"].append((x, y, third, fourth))
            elif address == 0x169D8:
                result["text" if y >= 45 else "titles"].append((x, y))
            elif address in (0x162A0, 0x163D4) and y >= 45:
                result["text"].append((x, y))
        else:
            if address == symbols["ycs_lcd_fill_rect"] and stack() == 0x1107:
                result["rows"].append((x, y, x + third, y + fourth, stack()))
            elif address == symbols["ycs_lcd_fill_rect"] and stack() == 0x07E0:
                assert third == fourth == 1
                result["dots"].append((x, y))
            elif address == symbols["ycs_lcd_blit_rgb565"]:
                result["icons"].append((x, y, third, fourth))
            elif address == symbols["ycs_lcd_draw_gbk"]:
                result["text" if y >= 45 else "titles"].append((x, y))
        uc.reg_write(UC_ARM_REG_PC, r(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook)
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    if not original:
        uc.reg_write(UC_ARM_REG_R0, 0)  # Selected row.
        uc.reg_write(UC_ARM_REG_R1, language)
    uc.emu_start(start | 1, 0x70000, count=100000)
    assert r(UC_ARM_REG_PC) == 0x70000
    return result


for language in (0, 1):
    for page in PAGES:
        old, new = trace(True, page, language), trace(False, page, language)
        assert len(old["titles"]) == 1, (language, page, old["titles"])
        for name in ("rows", "icons", "text", "titles", "dots"):
            if sorted(old[name]) != sorted(new[name]):
                raise AssertionError(
                    f"{page} language={language} {name}: "
                    f"original={old[name]} rebuilt={new[name]}"
                )
print("Seven menu layouts and saved-choice dots match the original in both languages")
