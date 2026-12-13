"""Exercise compiled rotary menu transitions in an offline Thumb emulator.

The display renderer is skipped; render_settings_emulated.py checks visuals.
No USB device or flash writer is opened here.
"""

from pathlib import Path
import re
import struct
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "build" / "tools"))
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_HOOK_CODE  # noqa: E402
from unicorn.arm_const import (  # noqa: E402
    UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_SP,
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


def skip_draw(_uc: Uc, address: int, _size: int, _user: object) -> None:
    if address == symbols["draw_page"]:
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))


uc.hook_add(UC_HOOK_CODE, skip_draw)


def put(name: str, value: int) -> None:
    uc.mem_write(symbols[name], bytes((value,)))


def get(name: str) -> int:
    return uc.mem_read(symbols[name], 1)[0]


def event(value: int) -> None:
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    uc.reg_write(UC_ARM_REG_R0, value)
    uc.emu_start(symbols["ycs_menu_handle"] | 1, 0x70000, count=100000)
    if uc.reg_read(UC_ARM_REG_PC) != 0x70000:
        raise AssertionError("menu handler did not return")


NEXT, PREVIOUS, PRESS = 3, 4, 1
put("current_page", 0)  # Type-C
put("selected", 0)
put("language_choice", 1)
put("shutdown_choice", 3)
put("rotation_choice", 2)
put("home_choice", 0)

event(NEXT)
assert get("current_page") == 11  # Type-C -> HDMI.
event(PRESS)
assert get("current_page") == 11  # Press requests a scan, not a page change.
event(NEXT)
assert get("current_page") == 1   # HDMI -> Lightning.
event(PREVIOUS)
assert get("current_page") == 11
event(PREVIOUS)
assert get("current_page") == 0

for expected in (11, 1, 2, 13, 3):  # HDMI, Lightning, Supply, USB, Settings.
    event(NEXT)
    assert get("current_page") == expected
event(PRESS)
assert get("current_page") == 4  # Display.
event(NEXT)
assert get("selected") == 1
event(PRESS)
assert get("current_page") == 6  # Rotation.
event(NEXT)
event(NEXT)
assert get("selected") == 2
event(PRESS)
assert (get("current_page"), get("rotation_choice")) == (4, 2)

event(PREVIOUS)  # Display Back wraps from first item.
assert get("selected") == 3
event(PRESS)
assert get("current_page") == 3
event(NEXT)
event(PRESS)
assert get("current_page") == 8  # Language.
event(NEXT)
event(PRESS)
assert (get("current_page"), get("language_choice")) == (3, 1)

event(NEXT)
event(NEXT)
event(PRESS)
assert get("current_page") == 9  # Factory Reset.
event(PRESS)
assert (get("current_page"), get("language_choice"),
        get("shutdown_choice"), get("rotation_choice"),
        get("home_choice")) == (3, 0, 3, 2, 0)

put("language_choice", 1)
event(PRESS)  # Settings Display.
event(NEXT)
event(NEXT)
event(PRESS)  # DefaultHome.
assert get("current_page") == 7
event(NEXT)
event(NEXT)
event(PRESS)  # CurveDetec is inert in the original.
assert (get("current_page"), get("home_choice")) == (7, 0)
event(PREVIOUS)
event(PRESS)  # PowerDetec becomes saved home.
assert (get("current_page"), get("home_choice")) == (4, 1)
event(PREVIOUS)
event(PRESS)  # Display Back.
assert get("current_page") == 3
event(PREVIOUS)
event(PRESS)  # Settings Back uses the saved PowerDetec home.
assert get("current_page") == 2

# Original About handler 0x17FB4 exits on either turn direction or a press.
for direction in (NEXT, PREVIOUS, PRESS):
    put("current_page", 10)
    put("selected", 0)
    event(direction)
    assert (get("current_page"), get("selected")) == (3, 0)

# The original driven scan renderers select Type-C or Lightning page state.
# Detection of a different connector must update subsequent button routing.
for connector, page in ((1, 0), (2, 1)):
    put("current_page", 2)
    put("selected", 3)
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    uc.reg_write(UC_ARM_REG_R0, connector)
    uc.emu_start(symbols["ycs_menu_select_connector"] | 1, 0x70000,
                 count=10000)
    assert uc.reg_read(UC_ARM_REG_PC) == 0x70000
    assert (get("current_page"), get("selected")) == (page, 0)
    event(NEXT)
    assert get("current_page") == (2 if page == 1 else 11)

# The added Settings row requires an explicit confirmation. Cancel and Back
# never request boot entry, and a confirmed request can be consumed only once.
put("current_page", 3)
put("selected", 0)
for _ in range(4):
    event(NEXT)
assert get("selected") == 4
event(PRESS)
assert get("current_page") == 12
event(NEXT)
event(PRESS)
assert get("current_page") == 3
assert get("update_requested") == 0
put("selected", 4)
event(PRESS)
assert get("current_page") == 12
event(PRESS)
assert get("update_requested") == 1
uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
uc.reg_write(UC_ARM_REG_LR, 0x70001)
uc.emu_start(symbols["ycs_menu_take_update_request"] | 1, 0x70000,
             count=10000)
assert uc.reg_read(UC_ARM_REG_R0) == 1
assert get("update_requested") == 0

print("Compiled rotary menu transitions passed")
