"""Execute the isolated update dispatcher with synthetic flash callbacks.

No probe, USB port, or device flash is accessed.
"""

from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "build" / "tools"))
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_MCLASS, UC_MODE_THUMB  # noqa: E402
from unicorn.arm_const import (UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0,
                               UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3,
                               UC_ARM_REG_SP)  # noqa: E402

TOOL = Path(r"C:\Program Files (x86)\GNU Arm Embedded Toolchain\10 2021.10\bin")
BUILD = ROOT / "build" / "firmware"
ELF = BUILD / "update_protocol_test.elf"
BIN = BUILD / "update_protocol_test.bin"


def run(*args: object) -> str:
    return subprocess.check_output([str(arg) for arg in args], text=True)


run(TOOL / "arm-none-eabi-gcc.exe", "-nostdlib", "-mcpu=cortex-m4", "-mthumb",
    "-Wl,-Ttext=0x10000", "-Wl,-e,ycs_update_handle",
    BUILD / "ycs_update_protocol.o", BUILD / "ycs_frame.o", "-o", ELF)
run(TOOL / "arm-none-eabi-objcopy.exe", "-O", "binary", ELF, BIN)
name_output = run(TOOL / "arm-none-eabi-nm.exe", ELF)
symbols = {
    name: int(address, 16)
    for address, name in re.findall(r"^([0-9a-f]+) [TtDdBb] (\w+)$",
                                    name_output, re.MULTILINE)
}

uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
uc.mem_map(0x10000, 0x10000)
uc.mem_write(0x10000, BIN.read_bytes())
uc.mem_map(0x20000000, 0x10000)
STATE = 0x20001000
REQUEST = 0x20001100
IO = 0x20001200
PAYLOAD = 0x20002000
RESPONSE = 0x20003000
SIZE = 0x20004000
RESTART = 0x20004004
STACK = 0x2000F000
CALLBACKS = {0x18000: "boot", 0x18010: "erase", 0x18020: "program",
             0x18030: "read", 0x18040: "delay"}
flash = bytearray(b"\xff" * 0x40000)
events: list[tuple] = []
read_failure = False
boot_failure = False
corrupt_read = False


def callback(emu: Uc, address: int, _size: int, _user: object) -> None:
    action = CALLBACKS.get(address)
    if action is None:
        return
    a0 = emu.reg_read(UC_ARM_REG_R0)
    a1 = emu.reg_read(UC_ARM_REG_R1)
    a2 = emu.reg_read(UC_ARM_REG_R2)
    a3 = emu.reg_read(UC_ARM_REG_R3)
    if action == "boot":
        events.append((action, a1))
        result = 1 if boot_failure else 0
    elif action == "erase":
        events.append((action, a1))
        flash[a1:a1 + 0x2000] = b"\xff" * 0x2000
        result = 0
    elif action == "program":
        events.append((action, a1, a3))
        flash[a1:a1 + a3] = bytes(emu.mem_read(a2, a3))
        result = 0
    elif action == "read":
        events.append((action, a1, a3))
        if not read_failure:
            data = bytearray(flash[a1:a1 + a3])
            if corrupt_read and data:
                data[0] ^= 1
            emu.mem_write(a2, bytes(data))
        result = 1 if read_failure else 0
    else:
        events.append((action, a1))
        result = 0
    emu.reg_write(UC_ARM_REG_R0, result)
    emu.reg_write(UC_ARM_REG_PC, emu.reg_read(UC_ARM_REG_LR))


uc.hook_add(UC_HOOK_CODE, callback)
uc.mem_write(IO, b"".join(value.to_bytes(4, "little") for value in
                          (0, 0x18001, 0x18011, 0x18021, 0x18031, 0x18041)))


def call(command: int, index: int, payload: bytes) -> tuple[int, bytes, int]:
    uc.mem_write(PAYLOAD, payload)
    request = bytes((4, command, index, 0)) + PAYLOAD.to_bytes(4, "little") + \
        len(payload).to_bytes(2, "little") + b"\0\0"
    uc.mem_write(REQUEST, request)
    uc.mem_write(SIZE, b"\0" * 8)
    uc.mem_write(STACK, (64).to_bytes(4, "little") +
                 SIZE.to_bytes(4, "little") + RESTART.to_bytes(4, "little"))
    for register, value in zip((UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2,
                                UC_ARM_REG_R3), (STATE, REQUEST, IO, RESPONSE)):
        uc.reg_write(register, value)
    uc.reg_write(UC_ARM_REG_SP, STACK)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    uc.emu_start(symbols["ycs_update_handle"] | 1, 0x70000, count=100000)
    size = int.from_bytes(uc.mem_read(SIZE, 4), "little")
    return (uc.reg_read(UC_ARM_REG_R0),
            bytes(uc.mem_read(RESPONSE, size)),
            int.from_bytes(uc.mem_read(RESTART, 1), "little"))


def ack(command: int, index: int, accepted: bool) -> bytes:
    value = ord("Y" if accepted else "N")
    return bytes((0xDA, 1, 0, 4, command, index, 1, value, value))


def original_ack(command: int, index: int, accepted: bool) -> bytes:
    original = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
    original.mem_map(0, 0x80000)
    original.mem_write(0xE000, (ROOT / "resources" / "Tail-YCS.bin").read_bytes())
    original.mem_map(0x1FFF8000, 0x10000)
    original.mem_write(0x1FFF8000,
                       (ROOT / "recovered" / "initialized_ram.bin").read_bytes())
    original.mem_write(0x1FFF8EB0 + 8, bytes((4, command, index)))
    captured: list[bytes] = []

    def intercept(emu: Uc, address: int, _size: int, _user: object) -> None:
        if address == 0x1F1FC:
            pointer = emu.reg_read(UC_ARM_REG_R0)
            length = emu.reg_read(UC_ARM_REG_R1)
            captured.append(bytes(emu.mem_read(pointer, length)))
            emu.reg_write(UC_ARM_REG_PC, emu.reg_read(UC_ARM_REG_LR))

    original.hook_add(UC_HOOK_CODE, intercept)
    original.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    original.reg_write(UC_ARM_REG_LR, 0x70001)
    original.reg_write(UC_ARM_REG_R0, int(accepted))
    original.reg_write(UC_ARM_REG_R1, index)
    original.emu_start(0x1D194 | 1, 0x70000, count=100000)
    assert len(captured) == 1
    return captured[0]


for original_command in (2, 3, 8):
    for original_index in (0, 7, 255):
        for accepted in (False, True):
            assert original_ack(original_command, original_index, accepted) == \
                ack(original_command, original_index, accepted)


assert call(8, 7, (1025).to_bytes(4, "little")) == (1, ack(8, 7, True), 0)
assert int.from_bytes(uc.mem_read(STATE, 4), "little") == 2
assert events == []
first = bytes(range(256)) * 4
assert call(3, 0, first) == (1, ack(3, 0, True), 0)
assert events == [("erase", 0), ("program", 0, 1024), ("delay", 50),
                  ("read", 0, 1024)]
assert flash[:1024] == first
events.clear()
assert call(3, 1, b"Z") == (1, ack(3, 1, True), 1)
assert events == [("program", 1024, 1), ("delay", 50), ("read", 1024, 1)]
events.clear()
read_failure = True
assert call(3, 1, b"Q") == (1, ack(3, 1, False), 1)
assert events[-1] == ("read", 1024, 1)
events.clear()
read_failure = False
assert call(8, 0, (8193).to_bytes(4, "little")) == (1, ack(8, 0, True), 0)
events.clear()
assert call(3, 8, first) == (1, ack(3, 8, True), 1)
assert events == [("erase", 8192), ("program", 8192, 1024),
                  ("delay", 50), ("read", 8192, 1024)]
events.clear()
corrupt_read = True
assert call(3, 8, first) == (1, ack(3, 8, False), 1)
assert events == [("erase", 8192), ("program", 8192, 1024),
                  ("delay", 50), ("read", 8192, 1024)]
events.clear()
corrupt_read = False
assert call(2, 0, b"\0") == (1, b"", 1)
assert events == [("boot", 0x11)]
boot_failure = True
assert call(2, 4, b"\0") == (1, ack(2, 4, False), 0)
print("Isolated compiled update protocol matches size, block, ACK, and boot-flag paths")
