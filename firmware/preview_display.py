"""Render a Supply Monitor layout preview using the image's exact font bytes.

This is a visual check for positioning and overlap. It does not run MCU code.
"""

from pathlib import Path
import struct
from PIL import Image, ImageDraw


ROOT = Path(__file__).resolve().parent.parent
image = (ROOT / "resources" / "Tail-YCS.bin").read_bytes()
screen = Image.new("RGB", (240, 284), (0, 0, 0))
pen = ImageDraw.Draw(screen)


def color(value: int) -> tuple[int, int, int]:
    return (((value >> 11) & 31) * 255 // 31,
            ((value >> 5) & 63) * 255 // 63,
            (value & 31) * 255 // 31)


def rectangle(x: int, y: int, width: int, height: int, rgb565: int) -> None:
    pen.rectangle((x, y, x + width - 1, y + height - 1), fill=color(rgb565))


def draw_char(x: int, y: int, ch: str, height: int, fg: int, bg: int) -> None:
    literal, first, width = {
        16: (0x161E0, 0x20, 8),
        24: (0x160D4, 0x20, 12),
        48: (0x164E8, 0x2E, 24),
    }[height]
    index = ord(ch) - first
    if not 0 <= index < 95:
        return
    stride = (width + 7) // 8
    start = struct.unpack_from("<I", image, literal - 0xE000)[0] - 0xE000
    bitmap = image[start + index * stride * height: start + (index + 1) * stride * height]
    for row in range(height):
        for column in range(width):
            bit = bitmap[row * stride + column // 8] & (0x80 >> (column % 8))
            screen.putpixel((x + column, y + row), color(fg if bit else bg))


def text(x: int, y: int, message: str, height: int, fg: int, bg: int) -> None:
    for ch in message:
        draw_char(x, y, ch, height, fg, bg)
        x += height // 2


def han(x: int, y: int, first: int, second: int) -> None:
    literal = 0x1629C
    start = struct.unpack_from("<I", image, literal - 0xE000)[0] - 0xE000
    for index in range(70):
        entry = image[start + index * 34: start + (index + 1) * 34]
        if entry[:2] == bytes((first, second)):
            for row in range(16):
                for column in range(16):
                    bit = entry[2 + row * 2 + column // 8] & (0x80 >> (column % 8))
                    screen.putpixel((x + column, y + row), color(0xFFFF if bit else 0))
            return


def rgb565_icon(x: int, y: int, literal: int, width: int, height: int) -> None:
    start = struct.unpack_from("<I", image, literal - 0xE000)[0] - 0xE000
    for row in range(height):
        for column in range(width):
            value = struct.unpack_from(">H", image, start + (row * width + column) * 2)[0]
            screen.putpixel((x + column, y + row), color(value))


def outline(x: int, y: int, width: int, height: int) -> None:
    pen.rectangle((x, y, x + width - 1, y + height - 1), outline=color(0xFFFF))


text(44, 5, "Supply Monitor", 16, 0xFFFF, 0)
pen.rectangle((160, 5, 193, 18), outline=color(0x2EE8))
rectangle(194, 9, 3, 7, 0x2EE8)
for x in (162, 170, 178, 186):
    rectangle(x, 7, 7, 11, 0x2EE8)
for y, shade in ((35, 0x0C9E), (87, 0x2EE8), (139, 0x73AF)):
    rectangle(5, y, 230, 50, shade)
text(185, 35, "VBUS", 24, 0xFFFF, 0x0C9E)
text(205, 61, "V", 24, 0xFFFF, 0x0C9E)
text(185, 88, "IBUS", 24, 0xFFFF, 0x2EE8)
text(205, 112, "A", 24, 0xFFFF, 0x2EE8)
text(190, 140, "PWR", 24, 0xFFFF, 0x73AF)
text(200, 165, "W", 24, 0xFFFF, 0x73AF)
for x, y, w in ((5, 191, 71), (76, 191, 81), (157, 191, 78),
                (5, 213, 71), (76, 213, 81), (157, 213, 78)):
    outline(x, y, w, 22)
outline(15, 193, 26, 16)
rectangle(15, 210, 26, 1, 0xFFFF)
han(51, 194, 0xA1, 0xC1)
text(80, 194, "D +", 16, 0x841F, 0)
text(162, 194, "D -", 16, 0xF81F, 0)
text(80, 217, "CC1", 16, 0x01CF, 0)
text(162, 217, "CC2", 16, 0x2B12, 0)
rgb565_icon(13, 222, 0x19788, 12, 14)
han(51, 220, 0xA1, 0xE6)
text(68, 260, "-----N/A-----", 16, 0xFFFF, 0)
text(40, 37, "4.951", 48, 0xFFFF, 0x0C9E)
text(40, 88, "0.172", 48, 0xFFFF, 0x2EE8)
text(40, 140, "0.855", 48, 0xFFFF, 0x73AF)
text(108, 194, "2.73V", 16, 0xFFFF, 0)
text(190, 194, "2.74V", 16, 0xFFFF, 0)
text(108, 218, "0.40V", 16, 0xFFFF, 0)
text(190, 218, "0.40V", 16, 0xFFFF, 0)
text(34, 219, "24", 16, 0xFFFF, 0)

output = ROOT / "build" / "monitor-preview.png"
output.parent.mkdir(parents=True, exist_ok=True)
screen.resize((720, 852), Image.Resampling.NEAREST).save(output)
print(output)
