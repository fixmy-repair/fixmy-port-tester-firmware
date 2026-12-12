"""Run the compiled connector scans against the original phase sequence.

GPIO, ADC, and delays are intercepted; no USB device is opened.
"""

from pathlib import Path
import re
import struct
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
STOCK_TIMING = "--stock" in sys.argv
sys.path.insert(0, str(ROOT / "build" / "tools"))
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_MCLASS, UC_MODE_THUMB, UC_HOOK_CODE  # noqa: E402
from unicorn.arm_const import (  # noqa: E402
    UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_SP,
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
events = []
read_values = []


def stub(_uc: Uc, address: int, _size: int, _user: object) -> None:
    if address == symbols["GPIO_SetPins"]:
        events.append(("high", uc.reg_read(UC_ARM_REG_R0), uc.reg_read(UC_ARM_REG_R1)))
    elif address == symbols["GPIO_ResetPins"]:
        events.append(("low", uc.reg_read(UC_ARM_REG_R0), uc.reg_read(UC_ARM_REG_R1)))
    elif address == symbols["ycs_select_channel"]:
        events.append(("select", uc.reg_read(UC_ARM_REG_R0)))
    elif address == symbols["DDL_DelayMS"]:
        events.append(("delay", uc.reg_read(UC_ARM_REG_R0)))
    elif address == symbols["ycs_adc_read"]:
        events.append(("adc", uc.reg_read(UC_ARM_REG_R0)))
        assert read_values, "ADC call exceeded the source-derived sample count"
        uc.reg_write(UC_ARM_REG_R0, read_values.pop(0))
    elif address in (symbols["ADC_Start"], symbols["ADC_Stop"]):
        events.append(("start" if address == symbols["ADC_Start"] else "stop",))
    else:
        return
    uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))


uc.hook_add(UC_HOOK_CODE, stub)


def call(name: str, argument: int) -> int:
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    uc.reg_write(UC_ARM_REG_R0, argument)
    uc.emu_start(symbols[name] | 1, 0x70000, count=100000)
    assert uc.reg_read(UC_ARM_REG_PC) == 0x70000
    return uc.reg_read(UC_ARM_REG_R0)


def only(kind: str):
    return [item for item in events if item[0] == kind]


def millivolts(raw: int) -> float:
    def f32(value: float) -> float:
        return struct.unpack("<f", struct.pack("<f", value))[0]
    return f32(f32(f32(float(raw)) * f32(3.3)) / f32(4096.0) * f32(1000.0))


OUT = 0x1FFFD000
raw = [100 * (index + 1) for index in range(24)]
read_values[:] = raw
call("ycs_connector_scan_type_c", OUT)
assert not read_values
assert [item[1] for item in only("select")] == [*range(7), *range(7), 3, 6, 2, 2, 2, 2]
assert [item[1] for item in only("adc")] == [6] * 16 + [6, 7] * 4
start, switch, channel, aux, activity = (
    (500, 400, 50, 100, 5) if STOCK_TIMING else (250, 200, 25, 50, 3)
)
assert [item[1] for item in only("delay")] == [start, *([channel] * 7), switch,
                                                *([channel] * 7), switch, aux, aux,
                                                *([channel] * 4)]
assert [item for item in events if item[0] in ("low", "high")] == [
    ("low", 0, 0x100), ("high", 0, 0x100),
    ("low", 1, 0x8000), ("high", 1, 0x8000),
    ("low", 1, 0x4000), ("high", 1, 0x4000),
]
values = struct.unpack("<19f", uc.mem_read(OUT, 19 * 4))
for index in range(7):
    assert abs(values[index] - millivolts(raw[index])) < 0.001
    assert abs(values[index + 8] - millivolts(raw[index + 7])) < 0.001
assert values[7] == values[15] == 0.0
assert abs(values[16] - millivolts(raw[14])) < 0.001
assert abs(values[17] - millivolts(raw[15])) < 0.001
average = struct.unpack("<f", struct.pack("<f",
    sum(millivolts(raw[i]) for i in (16, 18, 20, 22)) / 4))[0]
adjusted = struct.unpack("<f", struct.pack("<f",
    float(average - 0.2) if average > 0.2 else average))[0]
assert abs(values[18] - adjusted) < 0.001

events.clear()
read_values[:] = [0] * 24
call("ycs_connector_scan_type_c", OUT)
assert not read_values
assert struct.unpack("<f", uc.mem_read(OUT + 18 * 4, 4))[0] == 0.0

events.clear()
read_values[:] = [250 * (index + 1) for index in range(7)]
call("ycs_connector_scan_lightning", OUT)
assert not read_values
assert [item[1] for item in only("select")] == list(range(7))
assert [item[1] for item in only("adc")] == [7] * 7
assert [item[1] for item in only("delay")] == [start, *([channel] * 7)]
assert [item for item in events if item[0] in ("low", "high")] == [
    ("low", 1, 0x4000), ("high", 1, 0x4000),
]
values = struct.unpack("<7f", uc.mem_read(OUT, 7 * 4))
for index in range(7):
    assert abs(values[index] - millivolts(250 * (index + 1))) < 0.001

events.clear()
read_values[:] = [3000] * 7 + [4095] * 14
assert call("ycs_connector_detect", 1) == 2
assert not read_values
events.clear()
read_values[:] = [4095] * 7 + [3000] * 14
assert call("ycs_connector_detect", 1) == 1
assert not read_values
events.clear()
assert call("ycs_connector_detect", 3) == 0
assert events == []
for state, expected in ((1, 1), (2, 2)):
    for grounded_index in range(21):
        events.clear()
        read_values[:] = [0 if index == grounded_index else 4095
                          for index in range(21)]
        assert call("ycs_connector_detect_activity", state) == expected, (state, grounded_index)
        assert not read_values
        assert [item[1] for item in only("delay")] == [activity] * 42
events.clear()
read_values[:] = [4095] * 21
assert call("ycs_connector_detect_activity", 1) == 0
events.clear()
read_values[:] = [3500] + [4095] * 20
assert call("ycs_connector_detect_activity", 2) == 0
assert call("ycs_connector_detect_activity", 3) == 0
print("Compiled connector scans match phase order and detection thresholds",
      "with stock timing" if STOCK_TIMING else "with fast timing")
