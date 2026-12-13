"""Check the compiled USB Monitor's voltage-step and hold state offline."""

from pathlib import Path
import re
import struct
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "build" / "tools"))
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_MCLASS, UC_MODE_THUMB  # noqa: E402
from unicorn.arm_const import (  # noqa: E402
    UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_R1,
    UC_ARM_REG_R2, UC_ARM_REG_R3, UC_ARM_REG_S0, UC_ARM_REG_S1,
    UC_ARM_REG_S2, UC_ARM_REG_SP,
)

TOOL = Path(r"C:\Program Files (x86)\GNU Arm Embedded Toolchain\10 2021.10\bin")
elf = ROOT / "build" / "firmware" / "prototype.elf"
raw = (ROOT / "build" / "firmware" / "prototype.bin").read_bytes()
names = subprocess.check_output([str(TOOL / "arm-none-eabi-nm.exe"), str(elf)], text=True)
symbols = {
    name: int(address, 16)
    for address, name in re.findall(r"^([0-9a-f]+) [TtDdBb] (\w+)$", names, re.MULTILINE)
}
uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
uc.mem_map(0, 0x80000)
uc.mem_write(0xE000, raw)
uc.mem_map(0x1FFF8000, 0x10000)
uc.mem_map(0xE000E000, 0x2000)
uc.mem_write(0xE000ED88, (0x00F00000).to_bytes(4, "little"))


def sample(bus, current, power):
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    for reg, value in zip((UC_ARM_REG_S0, UC_ARM_REG_S1, UC_ARM_REG_S2),
                          (bus, current, power)):
        uc.reg_write(reg, struct.unpack("<I", struct.pack("<f", value))[0])
    for reg, value in zip((UC_ARM_REG_R0, UC_ARM_REG_R1,
                           UC_ARM_REG_R2, UC_ARM_REG_R3),
                          (3389, 3402, 496, 496)):
        uc.reg_write(reg, value)
    uc.emu_start(symbols["ycs_usb_monitor_store_sample"] | 1,
                 0x70000, count=20000)
    assert uc.reg_read(UC_ARM_REG_PC) == 0x70000
    return struct.unpack("<3f4H4B", uc.mem_read(symbols["latest"], 24))


first = sample(5.0, 0.2, 1.0)
assert first[-4:] == (1, 0, 1, 0), first
raised = sample(9.0, 1.0, 9.0)
assert raised[-4:] == (1, 0, 1, 1), raised
held = sample(0.0, 0.0, 0.0)
assert held[0] == 9.0 and held[-4:] == (1, 1, 1, 1), held
reconnected = sample(5.0, 0.1, 0.5)
assert reconnected[-4:] == (1, 0, 1, 0), reconnected
print("USB Monitor records a 5 V step, holds unplugged values, resets on reconnect")
