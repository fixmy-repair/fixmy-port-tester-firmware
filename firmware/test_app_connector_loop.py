"""Check connector transition and press-to-retest across three loop passes."""

from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "build" / "tools"))
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_MCLASS, UC_MODE_THUMB  # noqa: E402
from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_SP  # noqa: E402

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
passes = 0
uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
uc.mem_map(0, 0x80000)
uc.mem_write(0xE000, BIN.read_bytes())
uc.mem_map(0x1FFF8000, 0x10000)
uc.mem_map(0xE000E000, 0x2000)
uc.mem_write(0xE000ED88, (0x00F00000).to_bytes(4, "little"))


def stub(emu: Uc, address: int, _size: int, _user_data: object) -> None:
    global passes
    name = stubs.get(address)
    if name is None:
        return
    events.append(name)
    if name == "ycs_timer_take_telemetry":
        passes += 1
        if passes == 3:
            emu.emu_stop()
            return
    result = 0
    if name == "ycs_connector_detect_activity":
        result = 1  # The same Type-C connection remains across both passes.
    elif name == "ycs_buttons_poll":
        result = 1 if passes == 0 else 0  # Press after the first scan.
    elif name in ("ycs_power_monitor_sample", "ycs_temperature_init"):
        result = 0xFFFFFFFF
    emu.reg_write(UC_ARM_REG_R0, result)
    emu.reg_write(UC_ARM_REG_PC, emu.reg_read(UC_ARM_REG_LR))


uc.hook_add(UC_HOOK_CODE, stub)
uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
uc.reg_write(UC_ARM_REG_LR, 0x70001)
uc.emu_start(symbols["ycs_app_main"] | 1, 0x70000, count=100000)
assert passes == 3, passes
loop = events[events.index("ycs_timer_take_refresh"):]
transition = (
    "ycs_connector_detect_activity", "ycs_connectors_draw_test",
    "ycs_connector_scan_type_c", "ycs_connectors_store_type_c",
    "ycs_hdmi_set_scan", "ycs_menu_select_connector", "ycs_menu_draw",
)
positions = [loop.index(name) for name in transition]
assert positions == sorted(positions), loop
for name in transition[1:]:
    assert loop.count(name) == 2, (name, loop)
assert loop.count("ycs_connector_detect_activity") == 3, loop
assert "ycs_connector_scan_lightning" not in loop, loop
print("Compiled loop scans once on connect and once on press, then stays idle")
