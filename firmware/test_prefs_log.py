"""Execute the pure preference planner as Thumb code in an offline emulator."""

from __future__ import annotations

import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "build" / "tools"))
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_MCLASS, UC_MODE_THUMB  # noqa: E402
from unicorn.arm_const import (  # noqa: E402
    UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_R1,
    UC_ARM_REG_R2, UC_ARM_REG_R3, UC_ARM_REG_SP,
)

TOOL = Path(r"C:\Program Files (x86)\GNU Arm Embedded Toolchain\10 2021.10\bin")
BUILD = ROOT / "build" / "firmware"
ELF = BUILD / "prefs_log_test.elf"
BIN = BUILD / "prefs_log_test.bin"


def run(*args: object) -> str:
    return subprocess.check_output([str(a) for a in args], text=True)


run(TOOL / "arm-none-eabi-gcc.exe", "-nostdlib", "-mcpu=cortex-m4", "-mthumb",
    "-mfpu=fpv4-sp-d16", "-mfloat-abi=hard",
    "-Wl,-Ttext=0x10000", "-Wl,-e,ycs_prefs_plan_byte",
    "-I", ROOT / "firmware" / "include",
    BUILD / "ycs_prefs_log.o", BUILD / "ycs_prefs_store.o",
    ROOT / "firmware" / "tests" / "prefs_flash_sim.c", "-o", ELF)
run(TOOL / "arm-none-eabi-objcopy.exe", "-O", "binary", ELF, BIN)
symbols = {
    name: int(address, 16)
    for address, name in re.findall(
        r"^([0-9a-f]+) T (ycs_(?:prefs|test)_\w+)$",
        run(TOOL / "arm-none-eabi-nm.exe", ELF), re.MULTILINE,
    )
}
code = BIN.read_bytes()


def call(name: str, sectors: bytes, ident: int, value: int) -> tuple[int, bytes]:
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
    uc.mem_map(0x10000, (len(code) + 0xFFF) & ~0xFFF)
    uc.mem_write(0x10000, code)
    uc.mem_map(0x20000000, 0x10000)
    uc.mem_map(0xE000E000, 0x2000)
    uc.mem_write(0xE000ED88, (0x00F00000).to_bytes(4, "little"))
    uc.mem_write(0x20000000, bytes(sectors))
    uc.reg_write(UC_ARM_REG_SP, 0x2000F000)
    uc.mem_write(0x2000F000, (0x20005000).to_bytes(4, "little"))
    for register, number in zip(
        (UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3),
        (0x20000000, 0x20002000, ident, value),
    ):
        uc.reg_write(register, number)
    uc.reg_write(UC_ARM_REG_LR, 0x10F01)
    uc.emu_start(symbols[name] | 1, 0x10F00)
    return uc.reg_read(UC_ARM_REG_R0), bytes(uc.mem_read(0x20005000, 20))


def rollover(sectors: bytes, changed_id: int) -> tuple[int, bytes]:
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
    uc.mem_map(0x10000, (len(code) + 0xFFF) & ~0xFFF)
    uc.mem_write(0x10000, code)
    uc.mem_map(0x20000000, 0x10000)
    uc.mem_map(0xE000E000, 0x2000)
    uc.mem_write(0xE000ED88, (0x00F00000).to_bytes(4, "little"))
    uc.mem_write(0x20000000, bytes(sectors))
    uc.reg_write(UC_ARM_REG_SP, 0x2000F000)
    for register, number in zip(
        (UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3),
        (0x20000000, 0x20002000, changed_id, 0x20005000),
    ):
        uc.reg_write(register, number)
    uc.reg_write(UC_ARM_REG_LR, 0x10F01)
    uc.emu_start(symbols["ycs_prefs_plan_rollover"] | 1, 0x10F00)
    assert uc.reg_read(UC_ARM_REG_PC) == 0x10F00
    return uc.reg_read(UC_ARM_REG_R0), bytes(uc.mem_read(0x20005000, 524))


def empty() -> bytearray:
    return bytearray(b"\xff" * 0x4000)


def commit(flash: bytearray, ident: int, value: int,
           fail_step: int = 0, name: str = "ycs_test_commit") -> int:
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
    uc.mem_map(0x10000, (len(code) + 0xFFF) & ~0xFFF)
    uc.mem_write(0x10000, code)
    uc.mem_map(0x20000000, 0x10000)
    uc.mem_map(0xE000E000, 0x2000)
    uc.mem_write(0xE000ED88, (0x00F00000).to_bytes(4, "little"))
    uc.mem_write(0x20000000, bytes(flash))
    uc.reg_write(UC_ARM_REG_SP, 0x2000F000)
    for register, number in zip(
        (UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3),
        (0x20000000, ident, value, fail_step),
    ):
        uc.reg_write(register, number)
    uc.reg_write(UC_ARM_REG_LR, 0x10F01)
    uc.emu_start(symbols[name] | 1, 0x10F00)
    flash[:] = uc.mem_read(0x20000000, len(flash))
    return uc.reg_read(UC_ARM_REG_R0)


flash = empty()
result, plan = call("ycs_prefs_plan_byte", flash, 6, 5)
assert result == 1
assert int.from_bytes(plan[0:4], "little") == 0xA004
assert int.from_bytes(plan[4:8], "little") == 0xDFFC
assert plan[8:16] == bytes.fromhex("ff0601fd05ffffff")
assert plan[16:18] == b"\x01\x00"

flash[0:4] = bytes.fromhex("5555aaaa")
flash[4:12] = plan[8:16]
result, plan = call("ycs_prefs_plan_byte", flash, 6, 5)
assert result == 1 and plan[17] == 1
assert int.from_bytes(plan[0:4], "little") == 0xA004

result, plan = call("ycs_prefs_plan_byte", flash, 6, 10)
assert result == 1 and plan[17] == 0
assert int.from_bytes(plan[0:4], "little") == 0xA00C
assert int.from_bytes(plan[4:8], "little") == 0xA004
assert plan[8:16] == bytes.fromhex("ff0601f20affffff")

flash = empty()
flash[0:4] = b"\x00" * 4
result, plan = call("ycs_prefs_plan_byte", flash, 8, 2)
assert result == 1 and plan[16] == 1
assert int.from_bytes(plan[0:4], "little") == 0xC004

flash = empty()
flash[4:0x2000] = b"\x00" * (0x2000 - 4)
result, plan = call("ycs_prefs_plan_byte", flash, 9, ord("Q"))
assert result == 0  # An erased second sector is reserved for rollover.

flash[0x2000:0x2004] = b"\x00" * 4
result, _ = call("ycs_prefs_plan_byte", flash, 9, ord("Q"))
assert result == 0

flash = empty()
flash[0:4] = b"\x00" * 4
flash[0x2000:0x2004] = b"\x00" * 4
result, _ = call("ycs_prefs_plan_byte", flash, 6, 5)
assert result == 0

# A torn or unfamiliar sector marker must not permit a program operation.
for bad_offset in (0, 0x2000):
    flash = empty()
    flash[bad_offset:bad_offset + 4] = bytes.fromhex("5555aaab")
    before = bytes(flash)
    result, _ = call("ycs_prefs_plan_byte", flash, 6, 5)
    assert result == 0
    assert commit(flash, 6, 5) == 4
    assert bytes(flash) == before

flash = empty()
assert commit(flash, 6, 5) == 0
assert flash[:12] == bytes.fromhex("5555aaaaff0601fd05ffffff")
assert commit(flash, 6, 5) == 1
assert commit(flash, 6, 10) == 0
assert flash[12:20] == bytes.fromhex("ff0601f20affffff")
assert flash[4] == 0xAC
assert flash[12:20] == bytes.fromhex("ff0601f20affffff")

flash = empty()
assert commit(flash, 6, 5, fail_step=1) == 3
assert flash[:12] == b"\xff" * 12
assert commit(flash, 6, 5, fail_step=2) == 3
assert flash[:4] == bytes.fromhex("5555aaaa")
assert flash[4:12] == b"\xff" * 8
assert commit(flash, 6, 5) == 0
assert commit(flash, 6, 10, fail_step=2) == 3
assert flash[4] == 0xFF
assert flash[12:20] == bytes.fromhex("ff0601f20affffff")
assert commit(flash, 6, 10) == 0  # Reuse the fully written record.
assert flash[4] == 0xAC
assert flash[20:28] == b"\xff" * 8

flash = empty()
assert commit(flash, 6, 5, fail_step=-2) == 3
assert flash[4:12] == bytes.fromhex("ff0601fdffffffff")
result, plan = call("ycs_prefs_plan_byte", flash, 6, 5)
assert result == 1 and plan[17] == 0  # Header alone is not a saved value.
assert int.from_bytes(plan[0:4], "little") == 0xA00C
assert commit(flash, 6, 5) == 0
assert flash[4] == 0xAC
assert flash[12:20] == bytes.fromhex("ff0601fd05ffffff")

flash = empty()
assert commit(flash, 6, 5) == 0
assert commit(flash, 6, 10, fail_step=-1) == 3
assert flash[12:20] == bytes.fromhex("ff0601f2ffffffff")
assert commit(flash, 6, 10) == 0
assert flash[4] == 0xAC and flash[12] == 0xAC
assert flash[20:28] == bytes.fromhex("ff0601f20affffff")

# A matching record in a retired sector is not safe to keep: that sector can
# be erased at the next rollover, and the original reader still sees it first.
flash = empty()
flash[0:4] = b"\x00" * 4
flash[4:12] = bytes.fromhex("ff0601fd05ffffff")
flash[0x2000:0x2004] = bytes.fromhex("5555aaaa")
flash[0x2004:0x200C] = bytes.fromhex("ff0601f20affffff")
assert commit(flash, 6, 5) == 0
assert flash[4] == 0xFF and flash[0x2004] == 0xAC
assert flash[0x200C:0x2014] == bytes.fromhex("ff0601fd05ffffff")

flash = empty()
flash[4:0x2000] = b"\x00" * (0x2000 - 4)
before = bytes(flash)
assert commit(flash, 9, ord("Q")) == 4  # Unknown legacy contents: no erase.
assert bytes(flash) == before

# A completed source log can be compacted without dropping the version or
# other setting IDs. The changed setting is left out for a fresh final record.
flash = empty()
flash[0:4] = bytes.fromhex("5555aaaa")
flash[4:12] = bytes.fromhex("ff0601fd05ffffff")
version = bytearray(b"\xff\x00\x07\x00" + b"0101043" + b"\xff")
version[3] = 0
for byte in version[:3] + version[4:11]:
    version[3] ^= byte
flash[12:24] = version
flash[24:32] = bytes.fromhex("ff0701f801ffffff")
result, plan = rollover(flash, 6)
assert result == 1
assert int.from_bytes(plan[:4], "little") == 0xA000
assert int.from_bytes(plan[4:8], "little") == 0xC000
offsets = [int.from_bytes(plan[8 + i * 2:10 + i * 2], "little")
           for i in range(256)]
assert offsets[0] == 12 and offsets[7] == 24 and offsets[6] == 0xFFFF
assert int.from_bytes(plan[520:522], "little") == 24
assert int.from_bytes(plan[522:524], "little") == 2
copied = bytearray(flash)
assert commit(copied, 6, 10, name="ycs_test_rollover") == 0
assert copied[:4] == b"\x00" * 4
assert copied[0x2000:0x2004] == bytes.fromhex("5555aaaa")
assert copied[0x2004:0x2010] == version
assert copied[0x2010:0x2018] == bytes.fromhex("ff0701f801ffffff")
assert copied[0x2018:0x2020] == bytes.fromhex("ff0601f20affffff")

orphan = bytearray(flash)
orphan[0x2000:0x2004] = b"\x00" * 4
orphan[0x2004:0x200C] = bytes.fromhex("ff0901a651ffffff")
before = bytes(orphan)
assert rollover(orphan, 6)[0] == 0
assert commit(orphan, 6, 10, name="ycs_test_rollover") == 4
assert bytes(orphan) == before  # Never erase an orphaned retired-sector ID.

# A full A log rolls into B before any write erases the sole valid copy.
full = empty()
full[:4] = bytes.fromhex("5555aaaa")
for n in range(1023):
    full[4 + n * 8:12 + n * 8] = bytes.fromhex(
        "ff0601fd05ffffff" if n == 1022 else "ac0601fd05ffffff")
for interrupted_step in range(1, 5):
    attempt = bytearray(full)
    assert commit(attempt, 6, 10, fail_step=interrupted_step) == 3
    assert attempt[:4] in (bytes.fromhex("5555aaaa"), b"\x00" * 4)
    assert commit(attempt, 6, 10) == 0
    assert attempt[:4] == b"\x00" * 4, (interrupted_step, attempt[:4].hex())
    assert attempt[0x2000:0x200C] == bytes.fromhex(
        "5555aaaaff0601f20affffff")

reverse = empty()
reverse[:4] = b"\x00" * 4
reverse[4:12] = bytes.fromhex("ff0601fd05ffffff")
reverse[0x2000:] = full[:0x2000]
assert commit(reverse, 6, 10) == 0
assert reverse[:12] == bytes.fromhex("5555aaaaff0601f20affffff")
assert reverse[0x2000:0x2004] == b"\x00" * 4

with_orphan = bytearray(full)
with_orphan[0x2000:0x2004] = b"\x00" * 4
with_orphan[0x2004:0x200C] = bytes.fromhex("ff0701f801ffffff")
before = bytes(with_orphan)
assert commit(with_orphan, 6, 10) == 4
assert bytes(with_orphan) == before

# The transition after retiring the source marker is recoverable; two active
# sectors, an unfamiliar marker, and a torn active record are not safe plans.
flash[0:4] = b"\x00" * 4
assert rollover(flash, 6)[0] == 1
flash[0x2000:0x2004] = bytes.fromhex("5555aaaa")
assert rollover(flash, 6)[0] == 0  # B lacks IDs still readable from retired A.
flash[0:4] = bytes.fromhex("5555aaaa")
assert rollover(flash, 6)[0] == 0
flash[0x2000:0x2004] = bytes.fromhex("5555aaab")
assert rollover(flash, 6)[0] == 0
flash[0x2000:0x2004] = b"\xff" * 4
flash[4:12] = bytes.fromhex("ff0601fdffffffff")
assert rollover(flash, 6)[0] == 0

# Original model 4/command 2 saves boot flag ID 1 with value 0x11. This
# uses the same one-byte record format but must also survive a full log.
boot = empty()
assert commit(boot, 1, 0x11) == 0
assert boot[:12] == bytes.fromhex("5555aaaaff0101ee11ffffff")
assert commit(boot, 1, 0x11) == 1
boot = bytearray(full)
assert commit(boot, 1, 0x11) == 0
assert boot[:4] == b"\x00" * 4
assert boot[0x2000:0x2014] == bytes.fromhex(
    "5555aaaaff0601fd05ffffffff0101ee11ffffff")

print("Thumb preference planning and flash commit simulation passed")
