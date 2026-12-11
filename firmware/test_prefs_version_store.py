"""Exercise the compiled ID 0 commit path with simulated flash failures."""

from __future__ import annotations

from test_prefs_log import code, symbols, empty, commit

from unicorn import Uc, UC_ARCH_ARM, UC_MODE_MCLASS, UC_MODE_THUMB
from unicorn.arm_const import (
    UC_ARM_REG_LR, UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2,
    UC_ARM_REG_SP,
)

def version_record(value: bytes) -> bytes:
    assert len(value) == 7
    checksum = 0xFF ^ 7
    for byte in value:
        checksum ^= byte
    return bytes((0xFF, 0, 7, checksum)) + value + b"\xff"


def commit_version(flash: bytearray, value: bytes, fail_step: int = 0) -> int:
    assert len(value) == 7
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
    uc.mem_map(0x10000, (len(code) + 0xFFF) & ~0xFFF)
    uc.mem_write(0x10000, code)
    uc.mem_map(0x20000000, 0x10000)
    uc.mem_map(0xE000E000, 0x2000)
    uc.mem_write(0xE000ED88, (0x00F00000).to_bytes(4, "little"))
    uc.mem_write(0x20000000, bytes(flash))
    uc.mem_write(0x20005000, value)
    uc.reg_write(UC_ARM_REG_SP, 0x2000F000)
    uc.reg_write(UC_ARM_REG_R0, 0x20000000)
    uc.reg_write(UC_ARM_REG_R1, 0x20005000)
    uc.reg_write(UC_ARM_REG_R2, fail_step & 0xFFFFFFFF)
    uc.reg_write(UC_ARM_REG_LR, 0x18001)
    uc.emu_start(symbols["ycs_test_commit_version"] | 1, 0x18000)
    flash[:] = uc.mem_read(0x20000000, len(flash))
    return uc.reg_read(UC_ARM_REG_R0)


old, new = b"0101043", b"0101044"
flash = empty()
assert commit_version(flash, old) == 0
assert flash[:16] == bytes.fromhex("5555aaaa") + version_record(old)
assert commit_version(flash, old) == 1
assert commit_version(flash, new) == 0
assert flash[4] == 0xAC
assert flash[16:28] == version_record(new)

for fail in (1, 2, -2):
    attempt = empty()
    assert commit_version(attempt, old, fail) == 3
    assert commit_version(attempt, old) == 0
    assert attempt[4] == 0xAC if fail == -2 else attempt[4] == 0xFF
    assert version_record(old) in attempt

flash = empty()
assert commit_version(flash, old) == 0
assert commit_version(flash, new, fail_step=2) == 3
assert commit_version(flash, new) == 0
assert flash[4] == 0xAC
assert flash[16:28] == version_record(new)
assert flash[28:40] == b"\xff" * 12  # Reused completed record.

flash = empty()
assert commit_version(flash, old) == 0
assert commit_version(flash, new, fail_step=-1) == 3
assert flash[16:20] == version_record(new)[:4]
assert flash[20:28] == b"\xff" * 8
assert commit_version(flash, new) == 0
assert flash[4] == 0xAC and flash[16] == 0xAC
assert flash[28:40] == version_record(new)

for bad_offset in (0, 0x2000):
    attempt = empty()
    attempt[bad_offset:bad_offset + 4] = bytes.fromhex("5555aaab")
    before = bytes(attempt)
    assert commit_version(attempt, old) == 4
    assert bytes(attempt) == before

# A full source preserves all unrelated IDs while installing the new version.
full = empty()
full[:4] = bytes.fromhex("5555aaaa")
full[4:16] = version_record(old)
assert commit(full, 6, 5) == 0
for n in range(1020):
    start = 24 + n * 8
    full[start:start + 8] = bytes.fromhex("ac0601fd05ffffff")
full[24 + 1020 * 8:0x2000] = b"\x00" * (0x2000 - (24 + 1020 * 8))
before = bytes(full)
corrupt_result = commit_version(full, new)
assert corrupt_result == 4, corrupt_result  # Corrupt tail fails closed.
assert bytes(full) == before

# A valid full log has complete 8-byte records through the final reserved word.
full = empty()
full[:4] = bytes.fromhex("5555aaaa")
full[4:16] = version_record(old)
full[16:24] = bytes.fromhex("ff0601fd05ffffff")
for n in range(1020):
    start = 24 + n * 8
    full[start:start + 8] = bytes.fromhex("ac0601fd05ffffff")
for interrupted in range(1, 7):
    attempt = bytearray(full)
    interrupted_result = commit_version(attempt, new, interrupted)
    assert interrupted_result == 3, (interrupted, interrupted_result)
    assert commit_version(attempt, new) == 0
    assert attempt[:4] == b"\x00" * 4
    assert attempt[0x2000:0x2004] == bytes.fromhex("5555aaaa")
    assert attempt[0x2004:0x200C] == bytes.fromhex("ff0601fd05ffffff")
    assert attempt[0x200C:0x2018] == version_record(new)

print("Compiled version-record flash commit and recovery simulation passed")
