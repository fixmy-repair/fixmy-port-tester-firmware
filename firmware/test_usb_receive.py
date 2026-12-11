"""Run the compiled CDC receive ring and frame parser in a Thumb emulator."""

from pathlib import Path
import re
import struct
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "build" / "tools"))
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_THUMB  # noqa: E402
from unicorn.arm_const import (  # noqa: E402
    UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_R1,
    UC_ARM_REG_R2, UC_ARM_REG_SP,
)

TOOL = Path(r"C:\Program Files (x86)\GNU Arm Embedded Toolchain\10 2021.10\bin")
ELF = ROOT / "build" / "firmware" / "prototype.elf"
BIN = ROOT / "build" / "firmware" / "prototype.bin"
names = subprocess.check_output([str(TOOL / "arm-none-eabi-nm.exe"), str(ELF)], text=True)
symbols = {
    name: int(address, 16)
    for address, name in re.findall(r"^([0-9a-f]+) [TtDdBb] (\w+)$", names, re.MULTILINE)
}


def packet(model: int, command: int, payload: bytes) -> bytes:
    checksum = 0
    for value in payload:
        checksum ^= value
    return bytes((0xDA, len(payload) & 0xFF, len(payload) >> 8,
                  model, command, 0, 0, checksum)) + payload


def receive(burst: bytes) -> tuple[int, list[tuple[int, int, bytes]], int]:
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
    uc.mem_map(0, 0x80000)
    uc.mem_write(0xE000, BIN.read_bytes())
    uc.mem_map(0x1FFF8000, 0x10000)
    source, stream, output, byte_out = 0x1FFFB000, 0x1FFFA000, 0x1FFFA600, 0x1FFFA700
    uc.mem_write(source, burst)
    decoded = []
    errors = 0

    def call(name: str, *args: int) -> int:
        uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
        uc.reg_write(UC_ARM_REG_LR, 0x70001)
        for register, value in zip((UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2), args):
            uc.reg_write(register, value)
        uc.emu_start(symbols[name] | 1, 0x70000, count=200000)
        if uc.reg_read(UC_ARM_REG_PC) != 0x70000:
            raise AssertionError(f"{name} did not return")
        return uc.reg_read(UC_ARM_REG_R0)

    call("vcp_init")
    call("vcp_rxdata", source, len(burst))
    consumed = 0
    while call("ycs_usb_take", byte_out) == 1:
        consumed += 1
        result = call("ycs_stream_feed", stream, uc.mem_read(byte_out, 1)[0], output)
        if result == -1 or result == 0xFFFFFFFF:
            errors += 1
        elif result == 1:
            model, command = uc.mem_read(output, 2)
            pointer = struct.unpack("<I", uc.mem_read(output + 4, 4))[0]
            length = struct.unpack("<H", uc.mem_read(output + 8, 2))[0]
            decoded.append((model, command, bytes(uc.mem_read(pointer, length))))
    return consumed, decoded, errors


small = packet(1, 4, b"\x00")
consumed, decoded, errors = receive(b"noise" + small)
assert consumed == len(b"noise" + small)
assert decoded == [(1, 4, b"\x00")] and errors == 0

maximum = bytes(range(256)) * 5  # 0x500-byte maximum application payload.
burst = packet(4, 3, maximum)
consumed, decoded, errors = receive(burst)
assert consumed == len(burst) == 0x508
assert decoded == [(4, 3, maximum)] and errors == 0

corrupt = bytearray(packet(4, 5, b"\x00"))
corrupt[-1] ^= 1
consumed, decoded, errors = receive(bytes(corrupt) + small)
assert consumed == len(corrupt) + len(small)
assert decoded == [(1, 4, b"\x00")] and errors == 1

print("Compiled CDC receive and frame parser passed, including 0x500-byte payload")
