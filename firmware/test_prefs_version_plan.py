"""Execute the seven-byte version planner as compiled Thumb code offline."""

from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "build" / "tools"))
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_MCLASS, UC_MODE_THUMB  # noqa: E402
from unicorn.arm_const import (UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0,
                               UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3,
                               UC_ARM_REG_SP)  # noqa: E402

TOOL = Path(r"C:\Program Files (x86)\GNU Arm Embedded Toolchain\10 2021.10\bin")
BUILD = ROOT / "build" / "firmware"
ELF = BUILD / "prefs_version_plan_test.elf"
BIN = BUILD / "prefs_version_plan_test.bin"


def run(*args: object) -> str:
    return subprocess.check_output([str(arg) for arg in args], text=True)


run(TOOL / "arm-none-eabi-gcc.exe", "-nostdlib", "-mcpu=cortex-m4", "-mthumb",
    "-Wl,-Ttext=0x10000", "-Wl,-e,ycs_prefs_plan_version",
    BUILD / "ycs_prefs_log.o", "-o", ELF)
run(TOOL / "arm-none-eabi-objcopy.exe", "-O", "binary", ELF, BIN)
symbols = {
    name: int(address, 16)
    for address, name in re.findall(
        r"^([0-9a-f]+) T (ycs_prefs_\w+)$",
        run(TOOL / "arm-none-eabi-nm.exe", ELF), re.MULTILINE,
    )
}
code = BIN.read_bytes()


def call(name: str, sectors: bytes, version: bytes = b"0101043") -> tuple[int, bytes]:
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
    uc.mem_map(0x10000, (len(code) + 0xFFF) & ~0xFFF)
    uc.mem_write(0x10000, code)
    uc.mem_map(0x20000000, 0x10000)
    uc.mem_write(0x20000000, bytes(sectors))
    uc.mem_write(0x20004000, version)
    args = ((0x20000000, 0x20002000, 0x20004000, 0x20005000)
            if name == "ycs_prefs_plan_version" else
            (0x20000000, 0x20002000, 0x20005000, 0))
    for register, value in zip((UC_ARM_REG_R0, UC_ARM_REG_R1,
                                UC_ARM_REG_R2, UC_ARM_REG_R3), args):
        uc.reg_write(register, value)
    uc.reg_write(UC_ARM_REG_SP, 0x2000F000)
    uc.reg_write(UC_ARM_REG_LR, 0x10F01)
    uc.emu_start(symbols[name] | 1, 0x10F00, count=300000)
    assert uc.reg_read(UC_ARM_REG_PC) == 0x10F00
    return uc.reg_read(UC_ARM_REG_R0), bytes(uc.mem_read(0x20005000, 524))


def empty() -> bytearray:
    return bytearray(b"\xff" * 0x4000)


record = bytes((0xFF, 0, 7, 0xFF ^ 7 ^ ord('0') ^ ord('1') ^ ord('0') ^
                ord('1') ^ ord('0') ^ ord('4') ^ ord('3'))) + b"0101043\xff"
flash = empty()
ok, plan = call("ycs_prefs_plan_version", flash)
assert ok == 1 and int.from_bytes(plan[:4], "little") == 0xA004
assert int.from_bytes(plan[4:8], "little") == 0xDFFC
assert plan[8:20] == record and plan[20:22] == b"\x01\x00"

flash[:4] = bytes.fromhex("5555aaaa")
flash[4:16] = record
ok, plan = call("ycs_prefs_plan_version", flash)
assert ok == 1 and plan[21] == 1
assert int.from_bytes(plan[:4], "little") == 0xA004

ok, plan = call("ycs_prefs_plan_version", flash, b"0101044")
assert ok == 1 and plan[21] == 0
assert int.from_bytes(plan[:4], "little") == 0xA010
assert int.from_bytes(plan[4:8], "little") == 0xA004

full = empty()
full[:4] = bytes.fromhex("5555aaaa")
full[4:16] = record
full[16:24] = bytes.fromhex("ff0601fd05ffffff")
for offset in range(24, 8184, 8):
    full[offset:offset + 8] = bytes.fromhex("ac0601fd05ffffff")
assert call("ycs_prefs_plan_version", full, b"0101044")[0] == 0
ok, rollover = call("ycs_prefs_plan_rollover_version", full)
assert ok == 1
assert int.from_bytes(rollover[:4], "little") == 0xA000
assert int.from_bytes(rollover[4:8], "little") == 0xC000
assert int.from_bytes(rollover[8:10], "little") == 0xFFFF  # Changed ID 0 omitted.
assert int.from_bytes(rollover[8 + 6 * 2:10 + 6 * 2], "little") == 16
assert int.from_bytes(rollover[520:522], "little") == 12

print("Compiled version-record append and rollover planning passed")
