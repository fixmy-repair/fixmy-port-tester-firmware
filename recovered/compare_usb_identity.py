"""Compare original and rebuilt read-only USB identity payloads offline."""

from compare_connector_layout import BUILT, ORIGINAL, ROOT, symbols
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_THUMB
from unicorn.arm_const import (UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0,
                               UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3,
                               UC_ARM_REG_SP)


DEVICE_ID = b"0123456789ABCDEF01234567"


def original_payload(command: int, argument: int) -> tuple[bytes, int]:
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
    uc.mem_map(0, 0x80000)
    uc.mem_write(0xE000, ORIGINAL)
    uc.mem_map(0x1FFF8000, 0x10000)
    uc.mem_write(0x1FFF8000,
                 (ROOT / "recovered" / "initialized_ram.bin").read_bytes())
    uc.mem_write(0x1FFF8EB0 + 8, bytes((1, command, argument)))
    uc.mem_write(0x1FFF8528 + 0xC, b"0101043")
    payload: list[bytes] = []

    def hook(_uc: Uc, pc: int, _size: int, _user: object) -> None:
        if pc == 0x1D268:
            count = uc.reg_read(UC_ARM_REG_R0)
            pointer = uc.reg_read(UC_ARM_REG_R1)
            payload.append(bytes(uc.mem_read(pointer, count)))
        elif pc == 0x13140:
            uc.mem_write(uc.reg_read(UC_ARM_REG_R0), DEVICE_ID)
        elif pc != 0xE4B0:  # Diagnostic printf only.
            return
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook)
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    uc.emu_start(0x1248C | 1, 0x70000, count=100000)
    assert uc.reg_read(UC_ARM_REG_PC) == 0x70000
    expected = 92 if command == 4 else 2
    assert len(payload) == 1 and len(payload[0]) == expected
    return payload[0], uc.mem_read(0x1FFF8284, 1)[0]


def rebuilt_payload(command: int, argument: int) -> tuple[bytes, int]:
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
    uc.mem_map(0, 0x80000)
    uc.mem_write(0xE000, BUILT)
    uc.mem_map(0x1FFF8000, 0x10000)
    request, ident, output = 0x1FFFA000, 0x1FFFA100, 0x1FFFB000
    uc.mem_write(request, bytes((1, command, argument, 0)))
    uc.mem_write(ident, DEVICE_ID)
    uc.mem_write(symbols["ping_counter"], b"\x64")
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    args = ((request, ident, output, 128) if command == 4
            else (request, output, 128, 0))
    for register, value in zip((UC_ARM_REG_R0, UC_ARM_REG_R1,
                                UC_ARM_REG_R2, UC_ARM_REG_R3), args):
        uc.reg_write(register, value)
    name = "ycs_command_info" if command == 4 else "ycs_command_ping"
    uc.emu_start(symbols[name] | 1, 0x70000, count=100000)
    assert uc.reg_read(UC_ARM_REG_PC) == 0x70000
    length = uc.reg_read(UC_ARM_REG_R0)
    expected = 92 if command == 4 else 2
    assert length == expected + 8
    frame = bytes(uc.mem_read(output, length))
    checksum = 0
    for value in frame[8:]:
        checksum ^= value
    assert frame[:8] == bytes((0xDA, expected, 0, 1, command,
                               argument, 0, checksum))
    return frame[8:], uc.mem_read(symbols["ping_counter"], 1)[0]


if __name__ == "__main__":
    for command in (1, 4):
        for argument in (0, 0x2A, 0xFF):
            old = original_payload(command, argument)
            new = rebuilt_payload(command, argument)
            assert old == new, (command, argument, old, new)
    print("Original/rebuilt identity and ping payloads and counter matched")
