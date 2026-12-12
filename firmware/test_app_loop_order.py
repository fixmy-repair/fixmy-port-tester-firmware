"""Execute one compiled main-loop pass to check the original 0x1D744 order."""

from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "build" / "tools"))
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_MCLASS, UC_MODE_THUMB  # noqa: E402
from unicorn.arm_const import (  # noqa: E402
    UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_R1,
    UC_ARM_REG_R2, UC_ARM_REG_SP,
)

TOOL = Path(r"C:\Program Files (x86)\GNU Arm Embedded Toolchain\10 2021.10\bin")
ELF = ROOT / "build" / "firmware" / "prototype.elf"
BIN = ROOT / "build" / "firmware" / "prototype.bin"
names = subprocess.check_output([str(TOOL / "arm-none-eabi-nm.exe"), str(ELF)], text=True)
symbols = {
    name: int(address, 16)
    for address, name in re.findall(r"^([0-9a-f]+) [TtDdBb] (\w+)$", names, re.MULTILINE)
}
disassembly = subprocess.check_output(
    [str(TOOL / "arm-none-eabi-objdump.exe"), "-d", "--disassemble=ycs_app_main", str(ELF)],
    text=True,
)
stubs = {
    int(address, 16): name
    for address, name in re.findall(r"\bbl\s+([0-9a-f]+) <(\w+)>", disassembly)
}
events = []
last_addresses = []
uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
uc.mem_map(0, 0x80000)
uc.mem_write(0xE000, BIN.read_bytes())
uc.mem_map(0x1FFF8000, 0x10000)
uc.mem_map(0xE000E000, 0x2000)
uc.mem_write(0xE000ED88, (0x00F00000).to_bytes(4, "little"))


def call(name: str, *args: int) -> int:
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    for register, value in zip((UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2), args):
        uc.reg_write(register, value)
    uc.emu_start(symbols[name] | 1, 0x70000, count=200000)
    assert uc.reg_read(UC_ARM_REG_PC) == 0x70000
    return uc.reg_read(UC_ARM_REG_R0)


# Queue a valid model 1/command 1 frame before the main loop begins. The
# application must parse and respond to it before dispatching a knob press.
packet = bytes((0xDA, 1, 0, 1, 1, 0, 0, 0, 0))
source = 0x1FFFB000
uc.mem_write(source, packet)
call("vcp_init")
call("vcp_rxdata", source, len(packet))


def stub(emu: Uc, address: int, _size: int, _user_data: object) -> None:
    last_addresses.append(address)
    if len(last_addresses) > 16:
        last_addresses.pop(0)
    name = stubs.get(address)
    if name is None:
        return
    events.append(name)
    if name in ("ycs_usb_take", "ycs_stream_feed"):
        return  # Execute the compiled ring and parser on the queued frame.
    if name == "ycs_timer_take_telemetry":
        emu.reg_write(UC_ARM_REG_PC, 0x70000)
        return
    result = 0
    if name == "ycs_menu_connector_state":
        result = 3  # No connector page is selected.
    elif name == "ycs_buttons_poll":
        result = 1  # Short knob press; dispatch should occur this pass.
    elif name in ("ycs_power_monitor_sample", "ycs_temperature_init"):
        result = 0xFFFFFFFF  # Keep this check on loop order, not peripherals.
    elif name == "ycs_command_ping":
        result = 10  # A nonzero encoded response enables send and timer reset.
    emu.reg_write(UC_ARM_REG_R0, result)
    emu.reg_write(UC_ARM_REG_PC, emu.reg_read(UC_ARM_REG_LR))


uc.hook_add(UC_HOOK_CODE, stub)
uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
uc.reg_write(UC_ARM_REG_LR, 0x70001)
try:
    uc.emu_start(symbols["ycs_app_main"] | 1, 0x70000, count=100000)
except Exception:
    print("Last application addresses:", [hex(address) for address in last_addresses])
    raise
assert uc.reg_read(UC_ARM_REG_PC) == 0x70000
loop = events[events.index("ycs_timer_take_refresh"):]
ordered = (
    "ycs_timer_take_refresh", "ycs_connector_detect_activity", "ycs_buttons_poll",
    "ycs_usb_take", "ycs_stream_feed", "ycs_command_ping",
    "ycs_usb_send", "ycs_timer_reset_mode", "ycs_power_beep",
    "ycs_timer_note_button", "ycs_menu_handle", "ycs_timer_take_telemetry",
)
positions = [loop.index(name) for name in ordered]
assert positions == sorted(positions), loop
assert loop.count("ycs_stream_feed") == len(packet), loop
assert loop.count("ycs_command_ping") == 1, loop
print("Compiled loop handles a USB ping before dispatching the queued knob event")
