"""Build an OFFLINE second-generation HDMI scan diagnostic image.

This extends the supplied stock application in unused flash. The output is
unverified and is never sent to a device by this script. Its 20 numbered rows
are raw scan positions; the physical HDMI map is not established yet.
"""

from __future__ import annotations

import hashlib
import shutil
import struct
import subprocess
import sys
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
HERE = Path(__file__).resolve().parent
BUILD = ROOT / "build"
STOCK = ROOT / "升级固件" / "USBFIX_V0.4.6.bin"
STOCK_SHA256 = "ea1465b623be5e1831f4957b96b317403850b6a27d6f250d7e91c597137e64e7"
IMAGE_BASE = 0x5000
EXTENSION_BASE = 0x15400
EXPECTED = {
    0xED64: bytes.fromhex("ff f7 bc fe"),  # BL stock key 1
    0xE95A: bytes.fromhex("fc f7 07 f9"),  # BL stock Type-C drawing
    0xE986: bytes.fromhex("30 48 04 70"),  # page-ID load/store
}
SYMBOLS = {
    0xED64: "hdmi_key1_event",
    0xE95A: "draw_type_c_or_hdmi",
    0xE986: "store_page_state",
}


def thumb_bl(source: int, target: int) -> bytes:
    displacement = target - (source + 4)
    if source & 1 or target & 1 or not -(1 << 24) <= displacement < (1 << 24):
        raise ValueError("Thumb BL target outside signed 25-bit range")
    s = (displacement >> 24) & 1
    i1 = (displacement >> 23) & 1
    i2 = (displacement >> 22) & 1
    j1 = 1 ^ i1 ^ s
    j2 = 1 ^ i2 ^ s
    first = 0xF000 | (s << 10) | ((displacement >> 12) & 0x3FF)
    second = 0xD000 | (j1 << 13) | (j2 << 11) | ((displacement >> 1) & 0x7FF)
    return struct.pack("<HH", first, second)


def read_elf(path: Path) -> tuple[int, bytes, dict[str, int]]:
    data = path.read_bytes()
    if data[:6] != b"\x7fELF\x01\x01":
        raise ValueError("expected 32-bit little-endian ELF")
    shoff, = struct.unpack_from("<I", data, 32)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", data, 46)
    sections = [
        struct.unpack_from("<IIIIIIIIII", data, shoff + i * shentsize)
        for i in range(shnum)
    ]
    shstr = sections[shstrndx]
    names = data[shstr[4]:shstr[4] + shstr[5]]

    def name_at(table: bytes, index: int) -> str:
        return table[index:table.index(b"\0", index)].decode("ascii")

    section_names = [name_at(names, s[0]) for s in sections]
    for name, section in zip(section_names, sections):
        if section[2] & 2 and section[2] & 1:
            raise ValueError(f"patch requests writable runtime RAM: {name}")
        if section[1] in (4, 9):
            raise ValueError(f"unresolved relocations remain: {name}")
    text = sections[section_names.index(".text")]
    code = data[text[4]:text[4] + text[5]]
    symbols: dict[str, int] = {}
    symtab = sections[section_names.index(".symtab")]
    strtab = sections[symtab[6]]
    strings = data[strtab[4]:strtab[4] + strtab[5]]
    for offset in range(symtab[4], symtab[4] + symtab[5], symtab[9]):
        name, value, _, _, _, _ = struct.unpack_from("<IIIBBH", data, offset)
        if name:
            symbols[name_at(strings, name)] = value & ~1
    return text[3], code, symbols


def build() -> Path:
    if hashlib.sha256(STOCK.read_bytes()).hexdigest() != STOCK_SHA256:
        raise ValueError("stock BIN differs from the analyzed image")
    gcc = shutil.which("arm-none-eabi-gcc")
    if gcc is None:
        raise RuntimeError("GNU Arm Embedded Toolchain is required")
    BUILD.mkdir(exist_ok=True)
    elf = BUILD / "hdmi-probe.elf"
    command = [
        gcc, "-mcpu=cortex-m4", "-mthumb", "-mfpu=fpv4-sp-d16",
        "-mfloat-abi=hard", "-Os",
        "-ffreestanding", "-fno-builtin", "-fno-pic", "-fno-unwind-tables",
        "-fno-asynchronous-unwind-tables", "-fdata-sections",
        "-ffunction-sections", "-nostdlib", "-Wl,--gc-sections",
        "-T", str(HERE / "linker.ld"), str(HERE / "hdmi_probe.c"),
        str(HERE / "page_state.S"), "-o", str(elf),
    ]
    subprocess.run(command, check=True)
    base, code, symbols = read_elf(elf)
    if base != EXTENSION_BASE or not code:
        raise ValueError("extension did not link at its expected flash address")
    if any(name not in symbols for name in SYMBOLS.values()):
        raise ValueError("one or more hook symbols are missing")
    original = STOCK.read_bytes()[:-16]
    if len(original) > EXTENSION_BASE - IMAGE_BASE:
        raise ValueError("extension would overwrite the stock image")
    payload = bytearray(original)
    payload.extend(b"\xff" * (EXTENSION_BASE - IMAGE_BASE - len(payload)))
    payload.extend(code)
    for address, old in EXPECTED.items():
        offset = address - IMAGE_BASE
        if payload[offset:offset + len(old)] != old:
            raise ValueError(f"stock hook bytes changed at 0x{address:05x}")
        payload[offset:offset + len(old)] = thumb_bl(address, symbols[SYMBOLS[address]])
    sys.path.insert(0, str(ROOT / "protocol"))
    from package_image import make_image

    image = make_image(bytes(payload), version=47)
    output = BUILD / "USBFIX-HDMI-probe-v0.4.7-unverified.bin"
    output.write_bytes(image)
    print(f"OFFLINE ONLY: {output}")
    print(f"stock payload {len(original)} bytes; extended payload {len(payload)} bytes")
    print(f"extension 0x{base:x}-0x{base + len(code) - 1:x}")
    for address, name in SYMBOLS.items():
        print(f"hook 0x{address:05x} -> 0x{symbols[name]:05x} {name}")
    print(f"SHA-256 {hashlib.sha256(image).hexdigest()}")
    return output


if __name__ == "__main__":
    build()
