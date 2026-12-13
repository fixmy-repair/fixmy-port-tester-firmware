"""Render compiled Settings and submenu pages with an offline Thumb emulator.

The compiled menu code chooses geometry and calls LCD helpers. Only the
hardware-facing rectangle, text, and bitmap primitives are intercepted.
This does not run on or modify the Tail Plug.
"""

from pathlib import Path
import re
import struct
import subprocess
import sys

from PIL import Image, ImageDraw

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "build" / "tools"))
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_MCLASS, UC_MODE_THUMB, UC_HOOK_CODE  # noqa: E402
from unicorn.arm_const import (  # noqa: E402
    UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_R1,
    UC_ARM_REG_R2, UC_ARM_REG_R3, UC_ARM_REG_S0, UC_ARM_REG_S1,
    UC_ARM_REG_S2, UC_ARM_REG_SP,
)

TOOL = Path(r"C:\Program Files (x86)\GNU Arm Embedded Toolchain\10 2021.10\bin")
ELF = ROOT / "build" / "firmware" / "prototype.elf"
BIN = ROOT / "build" / "firmware" / "prototype.bin"
ORIGINAL = (ROOT / "resources" / "Tail-YCS.bin").read_bytes()


def rgb(value: int) -> tuple[int, int, int]:
    return ((value >> 11 & 31) * 255 // 31,
            (value >> 5 & 63) * 255 // 63,
            (value & 31) * 255 // 31)


def font_char(screen: Image.Image, x: int, y: int, code: int, height: int,
              fg: int, bg: int) -> None:
    literal, first, width = {
        12: (0x1615C, 0x20, 6),
        16: (0x161E0, 0x20, 8),
        24: (0x160D4, 0x20, 12),
        48: (0x164E8, 0x2E, 24),
    }[height]
    if code < first or code >= first + 95:
        return
    address = struct.unpack_from("<I", ORIGINAL, literal - 0xE000)[0] - 0xE000
    stride = (width + 7) // 8
    bitmap = ORIGINAL[address + (code - first) * stride * height:]
    for row in range(height):
        for column in range(width):
            bit = bitmap[row * stride + column // 8] & (0x80 >> (column % 8))
            if 0 <= x + column < 240 and 0 <= y + row < 284:
                screen.putpixel((x + column, y + row), rgb(fg if bit else bg))


def han_char(screen: Image.Image, x: int, y: int, first: int, second: int,
             height: int, fg: int, bg: int) -> None:
    base, count = (0x22C24, 54) if height == 24 else (0x222D8, 70)
    record_size = 2 + height * height // 8
    table = ORIGINAL[base - 0xE000:]
    for index in range(count):
        record = table[index * record_size:(index + 1) * record_size]
        if record[:2] != bytes((first, second)):
            continue
        bitmap = record[2:]
        stride = height // 8
        for row in range(height):
            for column in range(height):
                bit = bitmap[row * stride + column // 8] & (0x80 >> (column % 8))
                if 0 <= x + column < 240 and 0 <= y + row < 284:
                    screen.putpixel((x + column, y + row), rgb(fg if bit else bg))
        return


MAIN_PAGES = {"type_c": 0, "hdmi": 11, "lightning": 1,
              "monitor": 2, "usb_monitor": 13}
SETTINGS_PAGES = {
    "settings": 3, "display": 4, "shutdown": 5, "rotation": 6,
    "home": 7, "language": 8, "reset": 9, "about": 10,
    "update_confirm": 12,
}
PAGES = {**MAIN_PAGES, **SETTINGS_PAGES}


def render(page: str = "settings", selected: int = 0) -> Path:
    if page not in PAGES:
        raise ValueError(f"unknown page: {page}")
    symbols = {}
    by_name = {}
    names = subprocess.check_output([str(TOOL / "arm-none-eabi-nm.exe"), str(ELF)], text=True)
    for address, kind, name in re.findall(r"^([0-9a-f]+) ([TtDdBb]) (\w+)$", names, re.MULTILINE):
        by_name[name] = int(address, 16)
        if kind in "Tt":
            symbols[int(address, 16)] = name
    image = Image.new("RGB", (240, 284))
    pen = ImageDraw.Draw(image)
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
    uc.mem_map(0, 0x80000)
    uc.mem_write(0xE000, BIN.read_bytes())
    uc.mem_map(0x1FFF8000, 0x10000)
    uc.mem_write(by_name["current_page"], bytes((PAGES[page],)))
    uc.mem_write(by_name["selected"], bytes((selected,)))
    for name, value in (("language_choice", 1), ("shutdown_choice", 3),
                        ("rotation_choice", 2), ("home_choice", 0)):
        uc.mem_write(by_name[name], bytes((value,)))
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    uc.reg_write(UC_ARM_REG_R0, selected)
    uc.reg_write(UC_ARM_REG_R1, 1)  # English photographed menu.
    rotation_mode = 0

    def reg(number: int) -> int:
        return uc.reg_read(number)

    def stack_word(offset: int = 0) -> int:
        return struct.unpack("<I", uc.mem_read(reg(UC_ARM_REG_SP) + offset, 4))[0]

    def hook(_uc: Uc, address: int, _size: int, _user: object) -> None:
        nonlocal rotation_mode
        name = symbols.get(address)
        if name == "ycs_lcd_clear":
            pen.rectangle((0, 0, 239, 283), fill=rgb(reg(UC_ARM_REG_R0)))
        elif name == "ycs_lcd_fill_rect":
            x, y, width, height = (reg(n) for n in
                                   (UC_ARM_REG_R0, UC_ARM_REG_R1,
                                    UC_ARM_REG_R2, UC_ARM_REG_R3))
            if width and height:
                pen.rectangle((x, y, x + width - 1, y + height - 1),
                              fill=rgb(stack_word()))
        elif name == "ycs_lcd_blit_rgb565":
            x, y, width, height = (reg(n) for n in
                                   (UC_ARM_REG_R0, UC_ARM_REG_R1,
                                    UC_ARM_REG_R2, UC_ARM_REG_R3))
            pixels = uc.mem_read(stack_word(), width * height * 2)
            for row in range(height):
                for col in range(width):
                    value = struct.unpack_from(">H", pixels, (row * width + col) * 2)[0]
                    if 0 <= x + col < 240 and 0 <= y + row < 284:
                        image.putpixel((x + col, y + row), rgb(value))
        elif name == "ycs_lcd_draw_gbk":
            x, y, pointer, height = (reg(n) for n in
                                     (UC_ARM_REG_R0, UC_ARM_REG_R1,
                                      UC_ARM_REG_R2, UC_ARM_REG_R3))
            fg, bg = stack_word(), stack_word(4)
            data = bytes(uc.mem_read(pointer, 100)).split(b"\x00", 1)[0]
            index = 0
            while index < len(data):
                code = data[index]
                if code >= 0x80 and index + 1 < len(data):
                    han_char(image, x, y, code, data[index + 1], height, fg, bg)
                    x += height
                    index += 2
                else:
                    font_char(image, x, y, code, height, fg, bg)
                    x += height // 2
                    index += 1
        elif name == "ycs_lcd_draw_text":
            x, y, pointer, height = (reg(n) for n in
                                     (UC_ARM_REG_R0, UC_ARM_REG_R1,
                                      UC_ARM_REG_R2, UC_ARM_REG_R3))
            fg, bg = stack_word(), stack_word(4)
            data = bytes(uc.mem_read(pointer, 100)).split(b"\x00", 1)[0]
            for code in data:
                font_char(image, x, y, code, height, fg, bg)
                x += height // 2
        elif name == "ycs_lcd_draw_han":
            x, y, first, second = (reg(n) for n in
                                   (UC_ARM_REG_R0, UC_ARM_REG_R1,
                                    UC_ARM_REG_R2, UC_ARM_REG_R3))
            han_char(image, x, y, first, second, stack_word(),
                     stack_word(4), stack_word(8))
        elif name == "ycs_lcd_set_rotation":
            rotation_mode = reg(UC_ARM_REG_R0)
        elif name == "ycs_adc_read":
            uc.reg_write(UC_ARM_REG_R0, 0xA25)  # Four battery bars.
        elif name == "GPIO_ReadInputPins":
            uc.reg_write(UC_ARM_REG_R0, 0)  # Not charging.
        elif name == "ycs_signal_path_set_monitor":
            pass  # Page routing is electrical, not part of the pixel preview.
        else:
            return
        uc.reg_write(UC_ARM_REG_PC, reg(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook)
    def call(name: str, *args: int) -> None:
        uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
        uc.reg_write(UC_ARM_REG_LR, 0x70001)
        for register, value in zip((UC_ARM_REG_R0, UC_ARM_REG_R1,
                                    UC_ARM_REG_R2, UC_ARM_REG_R3), args):
            uc.reg_write(register, value)
        uc.emu_start(by_name[name] | 1, 0x70000, count=200000)
        if uc.reg_read(UC_ARM_REG_PC) != 0x70000:
            raise RuntimeError(f"{name} did not return normally")

    if page == "hdmi":
        # Values transcribed from the user's paired Type-C/HDMI photos of
        # one port. They exercise normal, low/ground, and unexpected-ground
        # states; this remains an offline rendering, not a live capture.
        samples = [0.0, 504.0, 1068.0, 0.0, 0.0, 506.0, 71.0,
                   0.0, 1057.0, 1072.0, 504.0, 501.0, 68.0,
                   501.0, 504.0, 0.0, 503.0, 394.0, 394.0]
        uc.mem_write(0x1FFF9000, struct.pack("<19f", *samples))
        call("ycs_hdmi_set_scan", 0x1FFF9000)
    if page == "usb_monitor":
        # Synthetic sample for an offline preview: a VBUS step above 5 V.
        uc.mem_write(by_name["latest"], struct.pack("<3f4H4B",
                     9.0, 1.5, 13.5, 3389, 3402, 496, 496,
                     1, 0, 1, 1))
    call("ycs_menu_draw")
    if page == "monitor":
        for register, value in zip((UC_ARM_REG_S0, UC_ARM_REG_S1, UC_ARM_REG_S2),
                                   (4.951, 0.172, 0.855)):
            uc.reg_write(register, struct.unpack("<I", struct.pack("<f", value))[0])
        call("ycs_monitor_draw_primary")
        call("ycs_monitor_draw_aux_raw", 3389, 3402, 496, 496)
        call("ycs_monitor_draw_temperature", 24)
    if rotation_mode == 1:
        image = image.rotate(180)
    output = ROOT / "build" / f"{page}-emulated.png"
    image.resize((720, 852), Image.Resampling.NEAREST).save(output)
    return output


if __name__ == "__main__":
    page = sys.argv[1] if len(sys.argv) > 1 else "settings"
    if page == "all":
        names = tuple(SETTINGS_PAGES)
        output = ROOT / "build" / "menu-emulated-contact.png"
        sheet = Image.new("RGB", (2880, 1704))
        for index, name in enumerate(names):
            tile = Image.open(render(name))
            sheet.paste(tile, ((index % 4) * 720, (index // 4) * 852))
        sheet.save(output)
        print(output)
    elif page == "main":
        output = ROOT / "build" / "main-emulated-contact.png"
        sheet = Image.new("RGB", (len(MAIN_PAGES) * 720, 852))
        for index, name in enumerate(MAIN_PAGES):
            sheet.paste(Image.open(render(name)), (index * 720, 0))
        sheet.save(output)
        print(output)
    else:
        selected = int(sys.argv[2]) if len(sys.argv) > 2 else 0
        print(render(page, selected))
