"""Check the linked HDMI pin map against the adapter and YCS scan routing."""

from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "build" / "tools"))
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_THUMB  # noqa: E402
from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_SP  # noqa: E402

TOOL = Path(r"C:\Program Files (x86)\GNU Arm Embedded Toolchain\10 2021.10\bin")
ELF = ROOT / "build" / "firmware" / "prototype.elf"
BIN = ROOT / "build" / "firmware" / "prototype.bin"
names = subprocess.check_output([str(TOOL / "arm-none-eabi-nm.exe"), str(ELF)], text=True)
symbols = {
    name: int(address, 16)
    for address, name in re.findall(r"^([0-9a-f]+) [Tt] (\w+)$", names, re.MULTILINE)
}
uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
uc.mem_map(0, 0x80000)
uc.mem_write(0xE000, BIN.read_bytes())
uc.mem_map(0x1FFF8000, 0x10000)


def call(name: str, pin: int) -> int:
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    uc.reg_write(UC_ARM_REG_R0, pin)
    uc.emu_start(symbols[name] | 1, 0x70000, count=1000)
    assert uc.reg_read(UC_ARM_REG_PC) == 0x70000
    return uc.reg_read(UC_ARM_REG_R0)


# Manufacturer board: HDMI 1..10 -> USB-C test contacts 2..11 (YCS B11..B02),
# HDMI 11..19 -> contacts 14..22 (YCS A02..A10). The YCS result renderer maps
# those contacts to its 19 scan slots. Four VBUS contacts share slot 18.
slots = [10, 11, 18, 14, 13, 12, 17, 18, 6, 5,
         9, 8, 18, 16, 4, 3, 2, 18, 1]
for pin, slot in enumerate(slots, 1):
    assert call("ycs_hdmi_scan_slot", pin) == slot, pin
assert [pin for pin in range(1, 20)
        if call("ycs_hdmi_scan_slot", pin) == 18] == [3, 8, 13, 18]
for pin in (0, 20, 255):
    assert call("ycs_hdmi_scan_slot", pin) == 255, pin

print("Linked HDMI mapping passed for 19 pins")
