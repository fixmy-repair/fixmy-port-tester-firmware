"""Redraw saved connector readings without another ADC scan or accumulating bias."""

from pathlib import Path
import re
import struct
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "build" / "tools"))
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_MCLASS, UC_MODE_THUMB  # noqa: E402
from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_SP  # noqa: E402

TOOL = Path(r"C:\Program Files (x86)\GNU Arm Embedded Toolchain\10 2021.10\bin")
elf = ROOT / "build" / "firmware" / "prototype.elf"
raw = (ROOT / "build" / "firmware" / "prototype.bin").read_bytes()
names = subprocess.check_output([str(TOOL / "arm-none-eabi-nm.exe"), str(elf)], text=True)
symbols = {
    name: int(address, 16)
    for address, name in re.findall(r"^([0-9a-f]+) [TtDdBb] (\w+)$", names, re.MULTILINE)
}
by_address = {address: name for name, address in symbols.items()}
uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
uc.mem_map(0, 0x80000)
uc.mem_write(0xE000, raw)
uc.mem_map(0x1FFF8000, 0x10000)
uc.mem_map(0xE000E000, 0x2000)
uc.mem_write(0xE000ED88, (0x00F00000).to_bytes(4, "little"))
seen = []
seen_lightning = []


def hook(emu, address, _size, _user):
    name = by_address.get(address, "")
    if name == "ycs_connectors_draw_type_c_results":
        pointer = emu.reg_read(UC_ARM_REG_R0)
        seen.append(struct.unpack("<19f", emu.mem_read(pointer, 76)))
        return
    if name == "ycs_connectors_draw_lightning_results":
        pointer = emu.reg_read(UC_ARM_REG_R0)
        seen_lightning.append(struct.unpack("<7f", emu.mem_read(pointer, 28)))
        return
    if name.startswith("ycs_lcd_") or name in (
        "ycs_battery_draw", "ycs_signal_path_set_monitor",
    ):
        emu.reg_write(UC_ARM_REG_PC, emu.reg_read(UC_ARM_REG_LR))


uc.hook_add(UC_HOOK_CODE, hook)


def call(name, *arguments):
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    for register, value in zip((UC_ARM_REG_R0,), arguments):
        uc.reg_write(register, value)
    uc.emu_start(symbols[name] | 1, 0x70000, count=200000)
    assert uc.reg_read(UC_ARM_REG_PC) == 0x70000, name


sample = [500.0] * 19
sample[4] = sample[3] = sample[13] = sample[12] = 504.0
uc.mem_write(0x1FFFD000, struct.pack("<19f", *sample))
call("ycs_connectors_store_type_c", 0x1FFFD000)
call("ycs_hdmi_set_scan", 0x1FFFD000)
uc.mem_write(symbols["current_page"], b"\x00")
call("ycs_menu_draw")
uc.mem_write(symbols["current_page"], b"\x0b")  # HDMI page, as after a turn.
call("ycs_menu_draw")
uc.mem_write(symbols["current_page"], b"\x00")
call("ycs_menu_draw")
assert len(seen) == 2
assert seen[0] == seen[1] == tuple(sample), seen
assert struct.unpack("<19f", uc.mem_read(symbols["saved_type_c"], 76)) == tuple(sample)
assert uc.mem_read(symbols["scan_valid"], 1) == b"\x01"
assert struct.unpack("<19f", uc.mem_read(symbols["latest_scan"], 76)) == tuple(sample)

lightning = [100.0 * (i + 1) for i in range(7)]
uc.mem_write(0x1FFFD100, struct.pack("<7f", *lightning))
call("ycs_connectors_store_lightning", 0x1FFFD100)
uc.mem_write(symbols["current_page"], b"\x01")
call("ycs_menu_draw")
uc.mem_write(symbols["current_page"], b"\x00")
call("ycs_menu_draw")
uc.mem_write(symbols["current_page"], b"\x01")
call("ycs_menu_draw")
assert seen_lightning == [tuple(lightning), tuple(lightning)]
print("Type-C, HDMI and Lightning readings survive page changes; redraws do not drift")
