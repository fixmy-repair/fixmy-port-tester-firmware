"""Exercise the compiled Supply Monitor mode alternation and hold flags."""

from pathlib import Path
import re
import struct
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "build" / "tools"))
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_MCLASS, UC_MODE_THUMB  # noqa: E402
from unicorn.arm_const import (  # noqa: E402
    UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_R1,
    UC_ARM_REG_S0, UC_ARM_REG_S1, UC_ARM_REG_SP,
)

TOOL = Path(r"C:\Program Files (x86)\GNU Arm Embedded Toolchain\10 2021.10\bin")
ELF = ROOT / "build" / "firmware" / "prototype.elf"
BIN = ROOT / "build" / "firmware" / "prototype.bin"
names = subprocess.check_output([str(TOOL / "arm-none-eabi-nm.exe"), str(ELF)], text=True)
symbols = {
    name: int(address, 16)
    for address, name in re.findall(r"^([0-9a-f]+) [TtDdBb] (\w+)$", names, re.MULTILINE)
}

uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
uc.mem_map(0, 0x80000)
uc.mem_write(0xE000, BIN.read_bytes())
uc.mem_map(0x1FFF8000, 0x10000)
uc.mem_map(0xE000E000, 0x2000)
uc.mem_write(0xE000ED88, (0x00F00000).to_bytes(4, "little"))
calls = []


def gpio_stub(uc: Uc, address: int, size: int, user_data: object) -> None:
    if address == symbols["TMRA_ClearStatus"]:
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))
        return
    if address == symbols["GPIO_SetPins"]:
        level = 1
    elif address == symbols["GPIO_ResetPins"]:
        level = 0
    else:
        return
    calls.append((uc.reg_read(UC_ARM_REG_R0), uc.reg_read(UC_ARM_REG_R1), level))
    uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))


uc.hook_add(UC_HOOK_CODE, gpio_stub)


def call(name: str, bus: float = 0.0, current: float = 0.0) -> None:
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    uc.reg_write(UC_ARM_REG_S0, struct.unpack("<I", struct.pack("<f", bus))[0])
    uc.reg_write(UC_ARM_REG_S1, struct.unpack("<I", struct.pack("<f", current))[0])
    uc.emu_start(symbols[name] | 1, 0x70000, count=10000)
    assert uc.reg_read(UC_ARM_REG_PC) == 0x70000


mode_one = [(2, 0x1000, 0), (2, 0x400, 0), (2, 0x800, 1)]
mode_zero = [(2, 0x1000, 0), (2, 0x400, 0), (2, 0x800, 0)]
call("ycs_monitor_mode_before_sample")
assert calls == mode_one
calls.clear()
call("ycs_monitor_mode_after_sample", 7.0, 0.2)
call("ycs_monitor_mode_before_sample")
assert calls == []  # Voltage above 6 V holds the mode.
call("ycs_monitor_mode_after_sample", 5.0, 0.05)
call("ycs_monitor_mode_before_sample")
assert calls == mode_zero  # Current at or below 0.1 A clears both holds.
calls.clear()
call("ycs_monitor_mode_after_sample", 5.0, 1.2)
call("ycs_monitor_mode_before_sample")
assert calls == []  # Current above 1 A holds the mode.
call("ycs_monitor_mode_after_sample", 5.0, 0.2)
call("ycs_monitor_mode_before_sample")
assert calls == []  # Intermediate current keeps the previous current hold.
call("ycs_monitor_mode_after_sample", 5.0, 0.1)
call("ycs_monitor_mode_before_sample")
assert calls == []  # float32(0.1) is above the original double 0.1 threshold.
call("ycs_monitor_mode_after_sample", 4.951, 0.172)
call("ycs_monitor_mode_before_sample")
assert calls == []  # Still held until current falls below 0.1 A.
call("ycs_monitor_mode_after_sample", 4.951, 0.05)
call("ycs_monitor_mode_before_sample")
assert calls == mode_one
uc.mem_write(symbols["monitor_ticks"], (51).to_bytes(4, "little"))
uc.mem_write(symbols["mode_ticks"], (51).to_bytes(4, "little"))
call("ycs_timer_reset_mode")
call("ycs_timer_take_mode")
assert uc.reg_read(UC_ARM_REG_R0) == 0  # Ping postpones the mode switch.
call("ycs_timer_take_monitor")
assert uc.reg_read(UC_ARM_REG_R0) == 1  # Measurement remains due.
uc.mem_write(symbols["mode_ticks"], (10000).to_bytes(4, "little"))
call("ycs_timer_irq")
assert int.from_bytes(uc.mem_read(symbols["mode_ticks"], 4), "little") == 0
uc.mem_write(symbols["telemetry_ticks"], (9).to_bytes(4, "little"))
call("ycs_timer_take_telemetry")
assert uc.reg_read(UC_ARM_REG_R0) == 0
call("ycs_timer_irq")
assert int.from_bytes(uc.mem_read(symbols["telemetry_ticks"], 4), "little") == 10
call("ycs_timer_take_telemetry")
assert uc.reg_read(UC_ARM_REG_R0) == 1
assert int.from_bytes(uc.mem_read(symbols["telemetry_ticks"], 4), "little") == 0
uc.mem_write(symbols["telemetry_ticks"], (200).to_bytes(4, "little"))
call("ycs_timer_take_telemetry")
assert uc.reg_read(UC_ARM_REG_R0) == 1
assert int.from_bytes(uc.mem_read(symbols["telemetry_ticks"], 4), "little") == 0
print("Compiled monitor mode and 32-bit telemetry timer behavior passed")
