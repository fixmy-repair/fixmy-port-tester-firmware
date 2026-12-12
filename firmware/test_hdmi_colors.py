"""Check the compiled HDMI result bands, including the expected ground pin."""

from pathlib import Path
import re
import struct
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "build" / "tools"))
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_MCLASS, UC_MODE_THUMB  # noqa: E402
from unicorn.arm_const import (  # noqa: E402
    UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_S0, UC_ARM_REG_SP,
)

tool = Path(r"C:\Program Files (x86)\GNU Arm Embedded Toolchain\10 2021.10\bin")
elf = ROOT / "build" / "firmware" / "prototype.elf"
names = subprocess.check_output([str(tool / "arm-none-eabi-nm.exe"), str(elf)], text=True)
symbols = {
    name: int(address, 16)
    for address, name in re.findall(r"^([0-9a-f]+) [Tt] (\w+)$", names, re.MULTILINE)
}
emu = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
emu.mem_map(0, 0x80000)
emu.mem_write(0xE000, (ROOT / "build" / "firmware" / "prototype.bin").read_bytes())
emu.mem_map(0x1FFF8000, 0x10000)
emu.mem_map(0xE000E000, 0x2000)
emu.mem_write(0xE000ED88, (0x00F00000).to_bytes(4, "little"))


def call(name: str, pin: int = 0, millivolts: float = 0.0) -> int:
    emu.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    emu.reg_write(UC_ARM_REG_LR, 0x70001)
    emu.reg_write(UC_ARM_REG_R0, pin)
    emu.reg_write(UC_ARM_REG_S0, struct.unpack("<I", struct.pack("<f", millivolts))[0])
    emu.emu_start(symbols[name] | 1, 0x70000, count=10000)
    assert emu.reg_read(UC_ARM_REG_PC) == 0x70000
    return emu.reg_read(UC_ARM_REG_R0)


assert call("reading_color", 1, 500.0) == 0x1107  # No scan yet.
emu.mem_write(0x1FFFD000, bytes(19 * 4))
call("ycs_hdmi_set_scan", 0x1FFFD000)
for voltage, expected in ((0, 0xF800), (99, 0xF800),
                          (100, 0x2EE8), (299, 0x2EE8),
                          (300, 0x2EE8), (1200, 0x2EE8),
                          (2300, 0x2EE8), (2301, 0xFFE0),
                          (9999, 0xFFE0), (10000, 0xF800)):
    assert call("reading_color", 1, float(voltage)) == expected, voltage
for voltage, expected in ((0, 0x2EE8), (99, 0x2EE8),
                          (100, 0xFFE0), (500, 0xFFE0),
                          (10000, 0xF800)):
    assert call("reading_color", 17, float(voltage)) == expected, voltage
print("Compiled HDMI colors pass short, normal, out-of-band, and ground cases")
