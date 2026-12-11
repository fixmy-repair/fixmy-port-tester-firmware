"""Check compiled monitor I2C transactions against the recovered call order."""

from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "build" / "tools"))
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_THUMB  # noqa: E402
from unicorn.arm_const import (  # noqa: E402
    UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_R1,
    UC_ARM_REG_R2, UC_ARM_REG_R3, UC_ARM_REG_SP,
)

TOOL = Path(r"C:\Program Files (x86)\GNU Arm Embedded Toolchain\10 2021.10\bin")
ELF = ROOT / "build" / "firmware" / "prototype.elf"
BIN = ROOT / "build" / "firmware" / "prototype.bin"
names = subprocess.check_output([str(TOOL / "arm-none-eabi-nm.exe"), str(ELF)], text=True)
symbols = {
    name: int(address, 16)
    for address, name in re.findall(r"^([0-9a-f]+) [TtDdBb] (\w+)$", names, re.MULTILINE)
}
stub_names = (
    "I2C_Cmd", "I2C_SWResetCmd", "I2C_Start", "I2C_TransAddr",
    "I2C_TransData", "I2C_Stop", "I2C_MasterReceiveDataAndStop",
    "I2C_AckConfig",
)
stubs = {symbols[name]: name for name in stub_names}

uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
uc.mem_map(0, 0x80000)
uc.mem_write(0xE000, BIN.read_bytes())
uc.mem_map(0x1FFF8000, 0x10000)
events = []
receive_values = iter((0x1354, 0x0060, 0x00BE))
bus = None
fail_rx_addr = False


def stub(uc: Uc, address: int, size: int, user_data: object) -> None:
    global bus
    name = stubs.get(address)
    if name is None:
        return
    r0, r1, r2, r3 = (uc.reg_read(register) for register in (
        UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3))
    if bus is None:
        bus = r0
    assert r0 == bus
    if name == "I2C_Cmd":
        events.append(("cmd", r1))
    elif name == "I2C_SWResetCmd":
        events.append(("reset", r1))
    elif name == "I2C_Start":
        assert r1 == 0x40000
        events.append(("start",))
    elif name == "I2C_TransAddr":
        assert (r1, r3) == (0x40, 0x40000)
        events.append(("addr", r2))
    elif name == "I2C_TransData":
        assert r3 == 0x40000
        events.append(("send", bytes(uc.mem_read(r1, r2))))
    elif name == "I2C_MasterReceiveDataAndStop":
        assert (r2, r3) == (2, 0x40000)
        value = next(receive_values)
        uc.mem_write(r1, value.to_bytes(2, "big"))
        events.append(("receive", value))
    elif name == "I2C_Stop":
        assert r1 == 0x40000
        events.append(("stop",))
    elif name == "I2C_AckConfig":
        events.append(("ack", r1))
    uc.reg_write(UC_ARM_REG_R0,
                 0xFFFFFFFF if name == "I2C_TransAddr" and
                 r2 == 1 and fail_rx_addr else 0)
    uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))


uc.hook_add(UC_HOOK_CODE, stub)


def call(name: str, *args: int) -> int:
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    for register, arg in zip((UC_ARM_REG_R0, UC_ARM_REG_R1), args):
        uc.reg_write(register, arg)
    uc.emu_start(symbols[name] | 1, 0x70000, count=10000)
    assert uc.reg_read(UC_ARM_REG_PC) == 0x70000
    return uc.reg_read(UC_ARM_REG_R0)


assert call("ycs_power_monitor_init") == 0
assert events == [
    ("cmd", 1), ("reset", 1), ("reset", 0), ("start",),
    ("addr", 0), ("send", b"\x00\x45\xff"), ("stop",), ("cmd", 0),
    ("cmd", 1), ("reset", 1), ("reset", 0), ("start",),
    ("addr", 0), ("send", b"\x05\x09\x1a"), ("stop",), ("cmd", 0),
]
events.clear()
sample_ptr = 0x1FFF9000
assert call("ycs_power_monitor_sample", sample_ptr) == 0
assert bytes(uc.mem_read(sample_ptr, 6)) == b"\x54\x13\x60\x00\xbe\x00"
for register, value in ((2, 0x1354), (4, 0x0060), (3, 0x00BE)):
    expected = [
        ("cmd", 1), ("reset", 1), ("reset", 0), ("start",),
        ("addr", 0), ("send", bytes([register])), ("stop",), ("cmd", 0),
        ("cmd", 1), ("reset", 1), ("reset", 0), ("start",),
        ("addr", 1), ("receive", value), ("ack", 0), ("cmd", 0),
    ]
    assert events[:len(expected)] == expected, (register, events[:len(expected)])
    del events[:len(expected)]
assert not events
events.clear()
fail_rx_addr = True
value_ptr = 0x1FFF9010
uc.mem_write(value_ptr, b"\x34\x12")
assert call("ycs_power_monitor_read16", 2, value_ptr) == 0xFFFFFFFF
assert bytes(uc.mem_read(value_ptr, 2)) == b"\x34\x12"
assert events[-4:] == [("addr", 1), ("ack", 0), ("stop",), ("cmd", 0)]
print("Compiled power monitor I2C register transactions passed")
