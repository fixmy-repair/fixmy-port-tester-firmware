"""Execute the reconstructed I2C3 setup and compare its calls with 0x166A4."""

from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "build" / "tools"))
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_THUMB  # noqa: E402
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
stub_names = (
    "GPIO_SetFunc", "FCG_Fcg1PeriphClockCmd", "I2C_DeInit",
    "I2C_StructInit", "I2C_Init", "I2C_BusWaitCmd",
)
stubs = {symbols[name]: name for name in stub_names}

uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
uc.mem_map(0, 0x80000)
uc.mem_write(0xE000, BIN.read_bytes())
uc.mem_map(0x1FFF8000, 0x10000)
events = []
bus = None


def stub(uc: Uc, address: int, size: int, user_data: object) -> None:
    global bus
    name = stubs.get(address)
    if name is None:
        return
    r0, r1, r2 = (uc.reg_read(register) for register in (
        UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2))
    if name == "GPIO_SetFunc":
        events.append(("pin", r0, r1, r2))
    elif name == "FCG_Fcg1PeriphClockCmd":
        events.append(("clock", r0, r1))
    elif name == "I2C_StructInit":
        uc.mem_write(r0, (0).to_bytes(4, "little") +
                     (50000).to_bytes(4, "little") +
                     (0).to_bytes(4, "little"))
        events.append(("defaults",))
    else:
        if bus is None:
            bus = r0
        assert r0 == bus
        if name == "I2C_DeInit":
            events.append(("deinit",))
        elif name == "I2C_Init":
            config = tuple(int.from_bytes(uc.mem_read(r1 + i, 4), "little")
                           for i in (0, 4, 8))
            events.append(("init", config))
        elif name == "I2C_BusWaitCmd":
            events.append(("buswait", r1))
    uc.reg_write(UC_ARM_REG_R0, 0)
    uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))


uc.hook_add(UC_HOOK_CODE, stub)
uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
uc.reg_write(UC_ARM_REG_LR, 0x70001)
uc.emu_start(symbols["ycs_i2c_bus_init"] | 1, 0x70000, count=10000)
assert uc.reg_read(UC_ARM_REG_PC) == 0x70000
assert uc.reg_read(UC_ARM_REG_R0) == 0
assert events == [
    ("pin", 2, 0x40, 0x31), ("pin", 2, 0x80, 0x30),
    ("clock", 0x40, 1), ("deinit",), ("defaults",),
    ("init", (1, 400000, 3)), ("buswait", 1),
], events
print("Compiled I2C3 pins, clock, timing and bus-wait setup passed")
