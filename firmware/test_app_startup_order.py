"""Check compiled application startup order against original 0x1D744."""

from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "build" / "tools"))
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_MCLASS, UC_MODE_THUMB  # noqa: E402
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
order = (
    "ycs_clock_init", "ycs_power_init", "ycs_lcd_bus_init", "ycs_lcd_init",
    "ycs_buttons_init", "ycs_connector_scan_init", "ycs_signal_path_init",
    "ycs_adc_init_main_inputs", "ycs_adc_init_channel5",
    "ycs_timer_init", "usb_dev_init", "ycs_temperature_init",
    "ycs_i2c_bus_init", "ycs_power_monitor_init",
    "ycs_signal_select_init", "cpsie i", "ycs_menu_init",
    "ycs_menu_shutdown_minutes", "ycs_timer_set_shutdown_minutes",
    "ycs_timer_start", "DDL_DelayMS", "ycs_menu_draw_splash",
    "DDL_DelayMS", "ycs_menu_draw", "ycs_power_beep",
    "ycs_adc_enable_averaging", "ycs_menu_connector_state",
    "ycs_adc_init_detection_inputs",
    "DDL_DelayMS", "ycs_menu_connector_state",
    "ycs_connector_detect_activity",
)
deferred = {"ycs_power_monitor_sample", "ycs_temperature_read",
            "ycs_monitor_draw_primary"}
stubs = {symbols[name]: name for name in set(order) | deferred
         if name != "cpsie i"}
events = []
delays = []
last_addresses = []
uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
uc.mem_map(0, 0x80000)
uc.mem_write(0xE000, BIN.read_bytes())
uc.mem_map(0x1FFF8000, 0x10000)
uc.mem_map(0xE000E000, 0x2000)
uc.mem_write(0xE000ED88, (0x00F00000).to_bytes(4, "little"))


def stub(uc: Uc, address: int, size: int, user_data: object) -> None:
    last_addresses.append(address)
    if len(last_addresses) > 16:
        last_addresses.pop(0)
    if bytes(uc.mem_read(address, 2)) == b"\x62\xb6":
        events.append("cpsie i")
    name = stubs.get(address)
    if name is None:
        return
    events.append(name)
    if name == "DDL_DelayMS":
        delays.append(uc.reg_read(UC_ARM_REG_R0))
    if name == "ycs_adc_init_detection_inputs":
        assert uc.reg_read(UC_ARM_REG_R0) == 3, "ADC setup must use the active home state"
    if name == "ycs_connector_detect_activity":
        uc.reg_write(UC_ARM_REG_PC, 0x70000)
        return
    result = 0
    if name == "ycs_menu_connector_state":
        result = 3  # Simulate the saved Supply Monitor home page.
    if name in ("ycs_power_monitor_sample", "ycs_temperature_read"):
        result = 0xFFFFFFFF  # Keep this check on startup order, not peripherals.
    uc.reg_write(UC_ARM_REG_R0, result)
    uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))


uc.hook_add(UC_HOOK_CODE, stub)
uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
uc.reg_write(UC_ARM_REG_LR, 0x70001)
try:
    uc.emu_start(symbols["ycs_app_main"] | 1, 0x70000, count=100000)
except Exception:
    print("Last startup addresses:", [hex(a) for a in last_addresses])
    raise
assert uc.reg_read(UC_ARM_REG_PC) == 0x70000
assert tuple(events) == order, events
assert deferred.isdisjoint(events), events
assert delays == [50, 100, 50], delays
print("Compiled startup enables ADC averaging and detection after the home screen")
