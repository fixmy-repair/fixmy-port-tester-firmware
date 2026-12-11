"""Check compiled low-battery decisions against original ADC5 boundaries."""

from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "build" / "tools"))
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_THUMB  # noqa: E402
from unicorn.arm_const import (  # noqa: E402
    UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_R1,
    UC_ARM_REG_R2,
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
sample = 0
adc_ok = True
charging = False
gpio_init_calls = []
pin_events = []
delay_calls = 0
adc_reads = 0
gpio_reads = 0
lcd_calls = 0


def stub(uc: Uc, address: int, size: int, user_data: object) -> None:
    global delay_calls, adc_reads, gpio_reads, lcd_calls
    if address == symbols["ycs_adc_try_read"]:
        adc_reads += 1
        assert uc.reg_read(UC_ARM_REG_R0) == 5
        if adc_ok:
            uc.mem_write(uc.reg_read(UC_ARM_REG_R1), sample.to_bytes(2, "little"))
        uc.reg_write(UC_ARM_REG_R0, int(adc_ok))
    elif address == symbols["GPIO_ReadInputPins"]:
        gpio_reads += 1
        assert (uc.reg_read(UC_ARM_REG_R0), uc.reg_read(UC_ARM_REG_R1)) == (0, 0x200)
        uc.reg_write(UC_ARM_REG_R0, int(charging))
    elif address == symbols["GPIO_Init"]:
        config = uc.reg_read(UC_ARM_REG_R2)
        gpio_init_calls.append((uc.reg_read(UC_ARM_REG_R0),
                                uc.reg_read(UC_ARM_REG_R1),
                                bytes(uc.mem_read(config, 4))))
        uc.reg_write(UC_ARM_REG_R0, 0)
    elif address == symbols["GPIO_SetPins"]:
        pin_events.append(("high", uc.reg_read(UC_ARM_REG_R0),
                           uc.reg_read(UC_ARM_REG_R1)))
    elif address == symbols["GPIO_ResetPins"]:
        pin_events.append(("low", uc.reg_read(UC_ARM_REG_R0),
                           uc.reg_read(UC_ARM_REG_R1)))
    elif address == symbols["DDL_DelayUS"]:
        assert uc.reg_read(UC_ARM_REG_R0) == 125
        delay_calls += 1
    elif address == symbols["GPIO_StructInit"]:
        uc.reg_write(UC_ARM_REG_R0, 0)
    elif address == symbols["ycs_lcd_fill_rect"]:
        lcd_calls += 1
    else:
        return
    uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))


uc.hook_add(UC_HOOK_CODE, stub)


def poll(home: bool = True) -> int:
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    uc.reg_write(UC_ARM_REG_R0, int(home))
    uc.reg_write(UC_ARM_REG_R1, 0)
    uc.emu_start(symbols["ycs_battery_refresh"] | 1, 0x70000, count=10000)
    assert uc.reg_read(UC_ARM_REG_PC) == 0x70000
    return uc.reg_read(UC_ARM_REG_R0)


adc_ok = False
assert poll() == 0  # A timeout must never request shutdown.
adc_ok = True
sample = 0x8F5
assert poll() == 0
sample = 0x8F4
assert poll() == 1  # First low reading warns on a home page.
assert poll() == 0  # The warning does not repeat continuously.
sample = 0x8CA
assert poll() == 2  # The critical boundary requests shutdown.
sample = 0x8F5
assert poll() == 0  # Recovery rearms the one-time warning.
sample = 0x8CA
assert poll() == 3
charging = True
assert poll() == 0  # Charge indication suppresses both events.
charging = False
sample = 0x8F4
assert poll(home=False) == 0  # Settings do not show a low warning.
assert poll(home=True) == 1


def refresh(draw: bool = True) -> int:
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    uc.reg_write(UC_ARM_REG_R0, 1)
    uc.reg_write(UC_ARM_REG_R1, int(draw))
    uc.emu_start(symbols["ycs_battery_refresh"] | 1, 0x70000, count=10000)
    assert uc.reg_read(UC_ARM_REG_PC) == 0x70000
    return uc.reg_read(UC_ARM_REG_R0)


sample = 0x8F5
assert poll() == 0  # Rearm before testing the combined refresh.
adc_reads = gpio_reads = lcd_calls = 0
sample = 0x8F4
assert refresh() == 1
assert (adc_reads, gpio_reads, lcd_calls) == (1, 1, 9)
adc_reads = gpio_reads = lcd_calls = 0
adc_ok = False
assert refresh() == 0  # A failed conversion cannot trigger an action.
assert (adc_reads, gpio_reads, lcd_calls) == (1, 1, 9)
adc_ok = True
adc_reads = gpio_reads = lcd_calls = 0
assert refresh(draw=False) == 0  # Safety still runs if LCD setup failed.
assert (adc_reads, gpio_reads, lcd_calls) == (1, 1, 0)


def power_call(name: str) -> None:
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    uc.emu_start(symbols[name] | 1, 0x70000, count=30000)
    assert uc.reg_read(UC_ARM_REG_PC) == 0x70000


power_call("ycs_power_init")
assert gpio_init_calls == [(1, 2, b"\x01\x00\x02\x00"),
                           (3, 4, b"\x00\x00\x02\x00")]
assert pin_events == [("high", 1, 2), ("low", 3, 4)]
pin_events.clear()
power_call("ycs_power_off")
assert pin_events == 500 * [("high", 3, 4), ("low", 3, 4)] + [("low", 1, 2)]
assert delay_calls == 1000
pin_events.clear()
power_call("ycs_power_off")
assert pin_events == 500 * [("high", 3, 4), ("low", 3, 4)] + [("low", 1, 2)]
assert delay_calls == 2000
print("Compiled battery and power-hold safety checks passed")
