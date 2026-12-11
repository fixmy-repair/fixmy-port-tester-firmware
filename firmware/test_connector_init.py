"""Verify the compiled connector drive pin startup sequence offline."""

from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "build" / "tools"))
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_THUMB  # noqa: E402
from unicorn.arm_const import (  # noqa: E402
    UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_R1,
    UC_ARM_REG_SP,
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
initialized = []
driven_high = []
driven_low = []
lcd_stubs = {symbols[name] for name in (
    "ycs_lcd_clear", "ycs_lcd_fill_rect", "ycs_lcd_draw_text",
    "ycs_lcd_draw_han", "ycs_lcd_blit_rgb565", "ycs_battery_draw",
)}


def peripheral_stub(uc: Uc, address: int, size: int, user_data: object) -> None:
    if address == symbols["GPIO_Init"]:
        initialized.append((uc.reg_read(UC_ARM_REG_R0), uc.reg_read(UC_ARM_REG_R1)))
    elif address == symbols["GPIO_SetPins"]:
        driven_high.append((uc.reg_read(UC_ARM_REG_R0), uc.reg_read(UC_ARM_REG_R1)))
    elif address == symbols["GPIO_ResetPins"]:
        driven_low.append((uc.reg_read(UC_ARM_REG_R0), uc.reg_read(UC_ARM_REG_R1)))
    elif address != symbols["GPIO_StructInit"] and address not in lcd_stubs:
        return
    uc.reg_write(UC_ARM_REG_R0, 0)
    uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))


uc.hook_add(UC_HOOK_CODE, peripheral_stub)
def call(name: str, arg: int = 0) -> None:
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    uc.reg_write(UC_ARM_REG_R0, arg)
    uc.emu_start(symbols[name] | 1, 0x70000, count=10000)
    assert uc.reg_read(UC_ARM_REG_PC) == 0x70000


call("ycs_connector_scan_init")
assert initialized == [(0, 0x100), (1, 0x8000), (1, 0x4000),
                       (2, 0x1000), (2, 0xE000)]
assert driven_high == [(1, 0x4000), (0, 0x100), (1, 0x8000),
                       (2, 0x1000)]

initialized.clear()
driven_high.clear()
call("ycs_signal_path_init")
assert initialized == [(1, 0x4), (2, 0x220)]
assert driven_low == [(2, 0x20), (2, 0x200), (1, 0x4)]
call("ycs_signal_path_set_monitor", 1)
assert driven_high == [(2, 0x20), (2, 0x200), (1, 0x4)]
driven_low.clear()
call("ycs_signal_path_set_monitor", 0)
assert driven_low == [(2, 0x20), (2, 0x200), (1, 0x4)]
driven_low.clear()
driven_high.clear()
call("ycs_connectors_draw_type_c")
call("ycs_connectors_draw_lightning")
call("ycs_monitor_draw_base")
assert driven_low == 2 * [(2, 0x20), (2, 0x200), (1, 0x4)]
assert driven_high == [(2, 0x20), (2, 0x200), (1, 0x4)]
print("Compiled connector and monitor path pin sequences match the original")
