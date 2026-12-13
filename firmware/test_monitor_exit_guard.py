"""Check the compiled monitor navigation guard against binary 0x166FC."""

from pathlib import Path
import re
import struct
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "build" / "tools"))
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_MCLASS, UC_MODE_THUMB  # noqa: E402
from unicorn.arm_const import (  # noqa: E402
    UC_ARM_REG_CPSR, UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0,
    UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3, UC_ARM_REG_S0, UC_ARM_REG_SP,
)

toolchain = Path(r"C:\Program Files (x86)\GNU Arm Embedded Toolchain\10 2021.10\bin")
image = (ROOT / "resources" / "Tail-YCS.bin").read_bytes()
assert struct.unpack_from("<d", image, 0x16804 - 0xE000)[0] == 0.5
# 0x16732 branches on carry from the soft-float <= comparison. Events 1/2
# bypass the warning at 0x16734..0x1673A; 3/4 reach it above 0.5 V.
assert image[0x16732 - 0xE000:0x1673C - 0xE000].hex() == "10d2022c0ed0012c0cd0"
original = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
original.mem_map(0, 0x80000)
original.mem_write(0xE000, image)
original.mem_map(0x1FFF8000, 0x10000)


def original_warns(volts: float) -> bool:
    rounded = struct.unpack("<f", struct.pack("<f", volts))[0]
    original.reg_write(UC_ARM_REG_R0, struct.unpack("<I", struct.pack("<d", rounded)[:4])[0])
    original.reg_write(UC_ARM_REG_R1, struct.unpack("<I", struct.pack("<d", rounded)[4:])[0])
    original.reg_write(UC_ARM_REG_R2, 0)
    original.reg_write(UC_ARM_REG_R3, struct.unpack("<II", struct.pack("<d", 0.5))[1])
    original.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    original.reg_write(UC_ARM_REG_LR, 0x70001)
    original.emu_start(0x20270 | 1, 0x70000, count=100000)
    return (original.reg_read(UC_ARM_REG_CPSR) & (1 << 29)) == 0

elf = ROOT / "build" / "firmware" / "prototype.elf"
binary = (ROOT / "build" / "firmware" / "prototype.bin").read_bytes()
names = subprocess.check_output([str(toolchain / "arm-none-eabi-nm.exe"), str(elf)], text=True)
symbols = {
    name: int(address, 16)
    for address, name in re.findall(r"^([0-9a-f]+) [TtDdBb] (\w+)$", names, re.MULTILINE)
}
uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
uc.mem_map(0, 0x80000)
uc.mem_write(0xE000, binary)
uc.mem_map(0x1FFF8000, 0x10000)
uc.mem_map(0xE000E000, 0x2000)
uc.mem_write(0xE000ED88, (0x00F00000).to_bytes(4, "little"))


def blocked(page: int, event: int, volts: float) -> bool:
    uc.mem_write(symbols["current_page"], bytes((page,)))
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    uc.reg_write(UC_ARM_REG_R0, event)
    uc.reg_write(UC_ARM_REG_S0, struct.unpack("<I", struct.pack("<f", volts))[0])
    uc.emu_start(symbols["ycs_menu_monitor_exit_blocked"] | 1,
                 0x70000, count=10000)
    assert uc.reg_read(UC_ARM_REG_PC) == 0x70000
    return uc.reg_read(UC_ARM_REG_R0) != 0


for event in (3, 4):
    for volts in (0.0, 0.5, 0.50001, 4.951):
        assert blocked(2, event, volts) == (
            original_warns(volts) if event == 4 else False)
    assert not blocked(3, event, 5.0)
for event in (1, 2):
    assert not blocked(2, event, 5.0)
assert not blocked(13, 4, 5.0)  # USB Monitor -> Supply Monitor.
assert blocked(13, 3, 5.0)      # USB Monitor -> Settings.

print("Powered monitor pages can switch; turns leaving the monitor path are guarded")
