"""Check the compiled LCD wake sequence against original 0x1593C.

SPI, GPIO, delay, and the large screen clear are intercepted in Thumb emulation.
No physical panel or USB device is touched.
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

uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
uc.mem_map(0, 0x80000)
uc.mem_write(0xE000, BIN.read_bytes())
uc.mem_map(0x1FFF8000, 0x10000)
events = []
dc = 0


def stub(_uc: Uc, address: int, _size: int, _user: object) -> None:
    global dc
    r0 = uc.reg_read(UC_ARM_REG_R0)
    r1 = uc.reg_read(UC_ARM_REG_R1)
    if address == symbols["GPIO_StructInit"]:
        pass
    elif address == symbols["GPIO_Init"]:
        events.append(("init", r0, r1))
    elif address == symbols["GPIO_SetPins"]:
        events.append(("high", r0, r1))
        if (r0, r1) == (1, 0x100):
            dc = 1
    elif address == symbols["GPIO_ResetPins"]:
        events.append(("low", r0, r1))
        if (r0, r1) == (1, 0x100):
            dc = 0
    elif address == symbols["DDL_DelayMS"]:
        events.append(("delay", r0))
    elif address == symbols["SPI_Trans"]:
        assert r0 == 0x40020000 and uc.reg_read(UC_ARM_REG_R2) == 1
        assert uc.reg_read(UC_ARM_REG_R3) == 0x20000000
        events.append(("data" if dc else "command", uc.mem_read(r1, 1)[0]))
    elif address == symbols["ycs_lcd_clear"]:
        events.append(("clear", r0))
    else:
        return
    uc.reg_write(UC_ARM_REG_R0, 0)
    uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))


uc.hook_add(UC_HOOK_CODE, stub)
uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
uc.reg_write(UC_ARM_REG_LR, 0x70001)
uc.emu_start(symbols["ycs_lcd_init"] | 1, 0x70000, count=100000)
assert uc.reg_read(UC_ARM_REG_PC) == 0x70000

# Command and argument bytes transcribed from init_lcd_panel at 0x1593C.
steps = [
    (0xFD, [0x06, 0x08]), (0x38, [0x01]), (0x61, [0x07, 0x04]),
    (0x62, [0x00, 0x44, 0x45]), (0x63, [0x41, 0x07, 0x12, 0x12]),
    (0x64, [0x37]), (0x65, [0x09, 0x10, 0x21]),
    (0x66, [0x09, 0x10, 0x21]), (0x67, [0x20, 0x40]),
    (0x68, [0x90, 0x4C, 0x7C, 0x66]), (0xB1, [0x0F, 0x02, 0x01]),
    (0xB4, [0x01]), (0xB5, [0x02, 0x02, 0x0A, 0x14]),
    (0xB6, [0x04, 0x01, 0x9F, 0x00, 0x02]), (0xDF, [0x11]),
    (0xE2, [0x22, 0x22, 0x21, 0x35, 0x36, 0x3F]),
    (0xE5, [0x3F, 0x35, 0x34, 0x21, 0x22, 0x22]),
    (0xE1, [0x35, 0x75]), (0xE4, [0x74, 0x35]),
    (0xE0, [0x06, 0x05, 0x0B, 0x12, 0x10, 0x10, 0x10, 0x15]),
    (0xE3, [0x15, 0x10, 0x11, 0x0E, 0x12, 0x0D, 0x06, 0x06]),
    (0xE6, [0x00, 0xFF]), (0xE7, [0x01, 0x04, 0x03, 0x03, 0x00, 0x12]),
    (0xE8, [0x00, 0x70, 0x00]), (0xEC, [0x52]),
    (0xF1, [0x01, 0x01, 0x02]), (0xF6, [0x09, 0x10, 0x00, 0x00]),
    (0xFD, [0xFA, 0xFC]), (0x3A, [0x05]), (0x35, [0x01]),
]
expected = []
for command, data in steps:
    expected.append(("command", command))
    expected.extend(("data", value) for value in data)
expected.extend([
    ("command", 0x36), ("command", 0x36), ("data", 0x08),
    ("command", 0x21), ("command", 0x21), ("command", 0x11),
    ("command", 0x29),
])
assert [event for event in events if event[0] in ("command", "data")] == expected
assert [event for event in events if event[0] == "delay"] == [
    ("delay", 10), ("delay", 200), ("delay", 120),
    ("delay", 200), ("delay", 10),
]
assert [event for event in events if event[0] == "init"] == [
    ("init", 5, 0x4), ("init", 1, 0x300),
]
assert [event for event in events if event[0] == "clear"] == [("clear", 0)]
assert events.index(("clear", 0)) < events.index(("command", 0x29))
assert events[-1] == ("high", 5, 0x4)
print("Compiled LCD reset, command stream, and display-on timing match original")
