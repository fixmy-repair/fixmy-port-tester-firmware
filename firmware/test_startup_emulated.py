"""Run the linked Thumb reset path through RAM initialization and VTOR setup."""

from pathlib import Path
import re
import struct
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "build" / "tools"))
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_THUMB  # noqa: E402
from unicorn.arm_const import (  # noqa: E402
    UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_SP,
)

TOOL = Path(r"C:\Program Files (x86)\GNU Arm Embedded Toolchain\10 2021.10\bin")
ELF = ROOT / "build" / "firmware" / "prototype.elf"
BIN = ROOT / "build" / "firmware" / "prototype.bin"
names = subprocess.check_output([str(TOOL / "arm-none-eabi-nm.exe"), str(ELF)], text=True)
symbols = {
    name: int(address, 16)
    for address, name in re.findall(r"^([0-9a-f]+) [TtDdBbAaRr] (\w+)$", names, re.MULTILINE)
}
raw = BIN.read_bytes()
stack, reset = struct.unpack_from("<II", raw)
for irq in (30, 80):
    vector = struct.unpack_from("<I", raw, (16 + irq) * 4)[0]
    assert vector == symbols[f"IRQ{irq:03d}_Handler"] | 1
uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
uc.mem_map(0, 0x80000)
uc.mem_write(0xE000, raw)
uc.mem_map(0x1FFF8000, 0x10000)
uc.mem_write(0x1FFF8000, b"\xA5" * 0x10000)
uc.mem_map(0x40050000, 0x1000)  # SRAM enable registers used by Reset_Handler.
uc.mem_map(0xE000E000, 0x2000)  # Cortex-M system control registers.
reached_app = False


def hook(uc: Uc, address: int, size: int, user_data: object) -> None:
    global reached_app
    if address == symbols["SystemCoreClockUpdate"]:
        # Clock register reset values are board-specific. SystemInit's FPU
        # and VTOR writes still execute; the clock calculation is separate.
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))
    elif address == symbols["ycs_app_main"]:
        reached_app = True
        uc.emu_stop()


uc.hook_add(UC_HOOK_CODE, hook)
uc.reg_write(UC_ARM_REG_SP, stack)
uc.emu_start(reset, 0, count=100000)
assert reached_app, "reset path did not reach ycs_app_main"
start, end = symbols["_sdata"], symbols["_edata"]
source = symbols["_sidata"]
assert bytes(uc.mem_read(start, end - start)) == raw[source - 0xE000:
                                                  source - 0xE000 + end - start]
start, end = symbols["_sbss"], symbols["_ebss"]
assert bytes(uc.mem_read(start, end - start)) == b"\x00" * (end - start)
assert int.from_bytes(uc.mem_read(0xE000ED08, 4), "little") == 0xE000
assert int.from_bytes(uc.mem_read(0xE000ED88, 4), "little") & 0x00F00000 == 0x00F00000
assert int.from_bytes(uc.mem_read(0x40050800, 4), "little") == 0x1100
assert int.from_bytes(uc.mem_read(0x40050804, 4), "little") == 0x76
assert int.from_bytes(uc.mem_read(0x4005080C, 4), "little") == 0x76
print("Compiled reset path reached app with copied data, cleared BSS, VTOR at 0xE000")
