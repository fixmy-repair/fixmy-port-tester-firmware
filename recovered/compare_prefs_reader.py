"""Compare original and rebuilt preference readers on controlled flash data.

The original EFM byte-copy routine is intercepted; the original 0x131BA
record walker and 0x128C0 reader themselves execute as shipped Thumb code.
No device connection or flash write is used.
"""

from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "build" / "tools"))
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_HOOK_CODE  # noqa: E402
from unicorn.arm_const import (  # noqa: E402
    UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_R1,
    UC_ARM_REG_R2, UC_ARM_REG_SP,
)

TOOL = Path(r"C:\Program Files (x86)\GNU Arm Embedded Toolchain\10 2021.10\bin")
ORIGINAL = (ROOT / "resources" / "Tail-YCS.bin").read_bytes()
BUILT = (ROOT / "build" / "firmware" / "prototype.bin").read_bytes()
ELF = ROOT / "build" / "firmware" / "prototype.elf"
names = subprocess.check_output([str(TOOL / "arm-none-eabi-nm.exe"), str(ELF)], text=True)
symbols = {
    name: int(address, 16)
    for address, name in re.findall(r"^([0-9a-f]+) [TtDdBb] (\w+)$", names, re.MULTILINE)
}


def machine(image: bytes, original: bool) -> Uc:
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
    uc.mem_map(0, 0x80000)
    uc.mem_write(0, b"\xff" * 0xE000)
    uc.mem_write(0xE000, image)
    uc.mem_map(0x1FFF8000, 0x10000)
    if original:
        uc.mem_write(0x1FFF8000, (ROOT / "recovered" / "initialized_ram.bin").read_bytes())

        def read_byte(emu: Uc, address: int, _size: int, _user: object) -> None:
            if address != 0x11E68:
                return
            source = emu.reg_read(UC_ARM_REG_R0)
            dest = emu.reg_read(UC_ARM_REG_R1)
            count = emu.reg_read(UC_ARM_REG_R2)
            emu.mem_write(dest, bytes(emu.mem_read(source, count)))
            emu.reg_write(UC_ARM_REG_R0, 0)
            emu.reg_write(UC_ARM_REG_PC, emu.reg_read(UC_ARM_REG_LR))

        uc.hook_add(UC_HOOK_CODE, read_byte)
    return uc


def call(emu: Uc, entry: int, ident: int) -> tuple[bool, int]:
    result_ptr = 0x1FFFE000
    emu.mem_write(result_ptr, b"\xa5\xa5\xa5\xa5")
    emu.reg_write(UC_ARM_REG_SP, 0x1FFFD000)
    emu.reg_write(UC_ARM_REG_LR, 0x70001)
    emu.reg_write(UC_ARM_REG_R0, ident)
    emu.reg_write(UC_ARM_REG_R1, result_ptr)
    emu.emu_start(entry | 1, 0x70000, count=300000)
    assert emu.reg_read(UC_ARM_REG_PC) == 0x70000
    success = emu.reg_read(UC_ARM_REG_R0)
    return (success == 0 if entry == 0x128C0 else success != 0,
            emu.mem_read(result_ptr, 1)[0])


def record(ident: int, value: int, length: int = 1) -> bytes:
    return bytes((0xFF, ident, length, 0xFF ^ ident ^ length ^ value,
                  value, 0xFF, 0xFF, 0xFF))


cases = []
empty = bytearray(b"\xff" * 0x4000)
cases.append(("empty", empty))
sector_a = bytearray(empty)
sector_a[:4] = bytes.fromhex("5555aaaa")
sector_a[4:12] = record(6, 5)
cases.append(("A active", sector_a))
both = bytearray(sector_a)
both[0x2000:0x2004] = bytes.fromhex("5555aaaa")
both[0x2004:0x200C] = record(6, 10)
cases.append(("A before B", both))
superseded = bytearray(both)
superseded[4] = 0xAC
cases.append(("superseded A", superseded))
retired = bytearray(both)
retired[:4] = b"\x00" * 4
cases.append(("retired marker ignored", retired))
later = bytearray(empty)
later[:4] = bytes.fromhex("5555aaaa")
later[4:12] = record(5, 1)
later[12:20] = record(6, 10)
cases.append(("skip earlier ID", later))
bad_checksum = bytearray(sector_a)
bad_checksum[7] ^= 0xFF
cases.append(("checksum ignored by original", bad_checksum))

for label, data in cases:
    old = machine(ORIGINAL, True)
    new = machine(BUILT, False)
    old.mem_write(0xA000, bytes(data))
    new.mem_write(0xA000, bytes(data))
    original_result = call(old, 0x128C0, 6)
    rebuilt_result = call(new, symbols["ycs_prefs_read_byte"], 6)
    assert original_result == rebuilt_result, (label, original_result, rebuilt_result)
    print(f"{label}: {original_result}")

print("Preference read behavior matches the original on normal sector states")
