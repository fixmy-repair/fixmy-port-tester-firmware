"""Execute original model-4 update dispatch in Unicorn with synthetic flash.

This never opens the USB device or programs physical flash. It checks the
source-level reconstruction's size, block, ACK, and restart behavior.
"""

from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "build" / "tools"))
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_MCLASS, UC_MODE_THUMB  # noqa: E402
from unicorn.arm_const import (UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0,
                               UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_SP)  # noqa: E402

REQUEST = 0x1FFF8EB0
COUNT = 0x1FFF838C
PAYLOAD = 0x1FFFA000
flash = bytearray(b"\xff" * 0x40000)
events: list[tuple] = []
replies: list[bytes] = []
corrupt_read = False
boot_save_failure = False

uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
uc.mem_map(0, 0x80000)
uc.mem_write(0xE000, (ROOT / "resources" / "Tail-YCS.bin").read_bytes())
uc.mem_map(0x1FFF8000, 0x10000)
uc.mem_write(0x1FFF8000,
             (ROOT / "recovered" / "initialized_ram.bin").read_bytes())


def intercept(emu: Uc, address: int, _size: int, _user: object) -> None:
    a0 = emu.reg_read(UC_ARM_REG_R0)
    a1 = emu.reg_read(UC_ARM_REG_R1)
    a2 = emu.reg_read(UC_ARM_REG_R2)
    result = 0
    if address == 0xE4B0:  # Diagnostic printf.
        pass
    elif address == 0x1F1FC:  # USB transmit, via the original ACK builder.
        replies.append(bytes(emu.mem_read(a0, a1)))
    elif address == 0x11F6C:
        events.append(("erase", a0))
        flash[a0:a0 + 0x2000] = b"\xff" * 0x2000
    elif address == 0x11AE4:
        events.append(("program", a0, a2))
        flash[a0:a0 + a2] = bytes(emu.mem_read(a1, a2))
    elif address == 0x115A0:
        events.append(("delay", a0))
    elif address == 0x11E68:
        events.append(("read", a0, a2))
        data = bytearray(flash[a0:a0 + a2])
        if corrupt_read and data:
            data[0] ^= 1
        emu.mem_write(a1, bytes(data))
    elif address == 0x143A4:
        events.append(("restart", a0))
    elif address == 0x12928:
        events.append(("boot_flag", a0, bytes(emu.mem_read(a1, 1)), a2))
        result = int(boot_save_failure)
    else:
        return
    emu.reg_write(UC_ARM_REG_R0, result)
    emu.reg_write(UC_ARM_REG_PC, emu.reg_read(UC_ARM_REG_LR))


uc.hook_add(UC_HOOK_CODE, intercept)


def dispatch(command: int, index: int, payload: bytes) -> tuple[int, list[tuple], list[bytes]]:
    events.clear()
    replies.clear()
    uc.mem_write(PAYLOAD, payload)
    uc.mem_write(REQUEST + 4, len(payload).to_bytes(4, "little"))
    uc.mem_write(REQUEST + 8, bytes((4, command, index)))
    uc.mem_write(REQUEST + 16, PAYLOAD.to_bytes(4, "little"))
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    uc.emu_start(0x1248D, 0x70000, count=200000)
    assert uc.reg_read(UC_ARM_REG_PC) == 0x70000
    return int.from_bytes(uc.mem_read(COUNT, 4), "little"), events[:], replies[:]


def ack(command: int, index: int, yes: bool) -> bytes:
    value = ord("Y" if yes else "N")
    return bytes((0xDA, 1, 0, 4, command, index, 1, value, value))


for size, blocks in ((0, 0), (1, 1), (1024, 1), (1025, 2),
                     (8192, 8), (8193, 9), (180424, 177)):
    count, trace, reply = dispatch(8, 7, size.to_bytes(4, "little"))
    assert (count, trace, reply) == (blocks, [], [ack(8, 7, True)]), size

count, trace, reply = dispatch(8, 0, (8193).to_bytes(4, "little"))
assert count == 9
block = bytes(range(256)) * 4
for index in (0, 1, 7, 8):
    count, trace, reply = dispatch(3, index, block)
    expected = ([('erase', index * 1024)] if index % 8 == 0 else [])
    expected += [('program', index * 1024, 1024), ('delay', 50),
                 ('read', index * 1024, 1024)]
    if index == 8:
        expected.append(('restart', 0))
    assert (count, trace, reply) == (9, expected, [ack(3, index, True)]), index

corrupt_read = True
count, trace, reply = dispatch(3, 8, block)
assert count == 9
assert trace == [('erase', 8192), ('program', 8192, 1024),
                 ('delay', 50), ('read', 8192, 1024), ('restart', 0)]
assert reply == [ack(3, 8, False)]

count, trace, reply = dispatch(2, 4, b"\x00")
assert trace == [("boot_flag", 1, b"\x11", 1), ("restart", 0)]
assert reply == []
boot_save_failure = True
count, trace, reply = dispatch(2, 4, b"\x00")
assert trace == [("boot_flag", 1, b"\x11", 1)]
assert reply == [ack(2, 4, False)]

print("Original dispatcher matched size, block, and boot-flag paths")
