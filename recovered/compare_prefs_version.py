"""Compare the original seven-byte version-record reader with rebuilt Thumb.

Only synthetic flash is mapped; no device or physical flash is accessed.
"""

from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "build" / "tools"))
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_THUMB  # noqa: E402
from unicorn.arm_const import (UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0,
                               UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_SP)  # noqa: E402

TOOL = Path(r"C:\Program Files (x86)\GNU Arm Embedded Toolchain\10 2021.10\bin")
BUILD = ROOT / "build" / "firmware"
TEST_BUILD = ROOT / "build" / "tests"
ELF = BUILD / "prefs_version_test.elf"
BIN = BUILD / "prefs_version_test.bin"
OBJECT = TEST_BUILD / "prefs_version_read.o"


def run(*args: object) -> str:
    return subprocess.check_output([str(arg) for arg in args], text=True)


TEST_BUILD.mkdir(parents=True, exist_ok=True)
run(TOOL / "arm-none-eabi-gcc.exe", "-std=c11", "-Os", "-mcpu=cortex-m4",
    "-mthumb", "-DYCS_ALLOW_PREF_FLASH_WRITES=0",
    "-I", ROOT / "firmware" / "include", "-c",
    ROOT / "firmware" / "src" / "ycs_prefs.c", "-o", OBJECT)
run(TOOL / "arm-none-eabi-gcc.exe", "-nostdlib", "-mcpu=cortex-m4", "-mthumb",
    "-Wl,-Ttext=0x10000", "-Wl,-e,ycs_prefs_read_version",
    OBJECT, "-o", ELF)
run(TOOL / "arm-none-eabi-objcopy.exe", "-O", "binary", ELF, BIN)
symbols = {
    name: int(address, 16)
    for address, name in re.findall(
        r"^([0-9a-f]+) T (ycs_prefs_\w+)$",
        run(TOOL / "arm-none-eabi-nm.exe", ELF), re.MULTILINE,
    )
}
ENTRY = symbols["ycs_prefs_read_version"]
ORIGINAL = (ROOT / "resources" / "Tail-YCS.bin").read_bytes()
BUILT = BIN.read_bytes()


def version_record(value: bytes) -> bytes:
    assert len(value) == 7
    checksum = 0xFF ^ 7
    for byte in value:
        checksum ^= byte
    return bytes((0xFF, 0, 7, checksum)) + value + b"\xff"


def read_version(sectors: bytes, original: bool) -> tuple[bool, bytes]:
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
    uc.mem_map(0, 0x80000)
    uc.mem_write(0, b"\xff" * 0xE000)
    uc.mem_write(0xE000 if original else 0x10000, ORIGINAL if original else BUILT)
    uc.mem_write(0xA000, sectors)
    uc.mem_map(0x1FFF8000, 0x10000)
    if original:
        uc.mem_write(0x1FFF8000,
                     (ROOT / "recovered" / "initialized_ram.bin").read_bytes())

        def read_byte(emu: Uc, address: int, _size: int, _user: object) -> None:
            if address != 0x11E68:
                return
            source = emu.reg_read(UC_ARM_REG_R0)
            dest = emu.reg_read(UC_ARM_REG_R1)
            length = emu.reg_read(UC_ARM_REG_R2)
            emu.mem_write(dest, bytes(emu.mem_read(source, length)))
            emu.reg_write(UC_ARM_REG_R0, 0)
            emu.reg_write(UC_ARM_REG_PC, emu.reg_read(UC_ARM_REG_LR))

        uc.hook_add(UC_HOOK_CODE, read_byte)
    output = 0x1FFFE000
    uc.mem_write(output, b"\xa5" * 8)
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFD000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    uc.reg_write(UC_ARM_REG_R0, 0 if original else output)
    uc.reg_write(UC_ARM_REG_R1, output if original else 0)
    uc.emu_start((0x128C0 if original else ENTRY) | 1, 0x70000, count=300000)
    assert uc.reg_read(UC_ARM_REG_PC) == 0x70000
    success = uc.reg_read(UC_ARM_REG_R0)
    return (success == 0 if original else success != 0,
            bytes(uc.mem_read(output, 7)))


def empty() -> bytearray:
    return bytearray(b"\xff" * 0x4000)


cases: list[tuple[str, bytes]] = [("empty", bytes(empty()))]
first = empty()
first[:4] = bytes.fromhex("5555aaaa")
first[4:16] = version_record(b"0101043")
cases.append(("A active", bytes(first)))
both = bytearray(first)
both[0x2000:0x2004] = bytes.fromhex("5555aaaa")
both[0x2004:0x2010] = version_record(b"0101044")
cases.append(("A before B", bytes(both)))
both[4] = 0xAC
cases.append(("superseded A", bytes(both)))
both[:4] = b"\0" * 4
both[4] = 0xFF
cases.append(("retired marker ignored", bytes(both)))

for name, sectors in cases:
    old = read_version(sectors, True)
    new = read_version(sectors, False)
    assert old == new, (name, old, new)


def original_needs_update(cached: bytes) -> bool:
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
    uc.mem_map(0, 0x80000)
    uc.mem_write(0xE000, ORIGINAL)
    uc.mem_map(0x1FFF8000, 0x10000)
    version = 0x1FFFA000
    uc.mem_write(version, cached)
    writes: list[bytes] = []

    def intercept(emu: Uc, address: int, _size: int, _user: object) -> None:
        if address != 0x12928:
            return
        assert emu.reg_read(UC_ARM_REG_R0) == 0
        assert emu.reg_read(UC_ARM_REG_R2) == 7
        writes.append(bytes(emu.mem_read(emu.reg_read(UC_ARM_REG_R1), 7)))
        emu.reg_write(UC_ARM_REG_R0, 0)
        emu.reg_write(UC_ARM_REG_PC, emu.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, intercept)
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFD000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    uc.reg_write(UC_ARM_REG_R0, version)
    uc.emu_start(0x1D319, 0x70000, count=100000)
    assert writes == [] or writes == [b"0101043"]
    return bool(writes)


def rebuilt_needs_update(sectors: bytes) -> bool:
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
    uc.mem_map(0, 0x80000)
    uc.mem_write(0x10000, BUILT)
    uc.mem_write(0xA000, sectors)
    uc.mem_map(0x1FFF8000, 0x10000)
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFD000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    uc.emu_start(symbols["ycs_prefs_version_needs_update"] | 1,
                 0x70000, count=100000)
    return uc.reg_read(UC_ARM_REG_R0) != 0


for name, sectors in cases:
    success, value = read_version(sectors, True)
    old = original_needs_update(value if success else b"\0" * 7)
    new = rebuilt_needs_update(sectors)
    assert old == new, (name, old, new)

print("Original/rebuilt seven-byte version reads and update decisions matched five sector states")
