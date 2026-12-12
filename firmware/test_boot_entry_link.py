"""Exercise the compiled USB boot-entry gate without touching hardware."""

from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "build" / "tools"))
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_HOOK_MEM_WRITE, UC_MODE_MCLASS, UC_MODE_THUMB  # noqa: E402
from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_SP  # noqa: E402

TOOL = Path(r"C:\Program Files (x86)\GNU Arm Embedded Toolchain\10 2021.10\bin")
elf = ROOT / "build" / "firmware" / "prototype.elf"
raw = (ROOT / "build" / "firmware" / "prototype.bin").read_bytes()
names = subprocess.check_output([str(TOOL / "arm-none-eabi-nm.exe"), str(elf)], text=True)
symbols = {
    name: int(address, 16)
    for address, name in re.findall(r"^([0-9a-f]+) [Tt] (\w+)$", names, re.MULTILINE)
}
listing = subprocess.check_output(
    [str(TOOL / "arm-none-eabi-objdump.exe"), "-d", "--disassemble=ycs_app_main", str(elf)],
    text=True,
)
assert "<enter_usb_update_mode>" in listing
assert "ycs_prefs_write_boot_flag" in symbols


def trial(stack: int, reset: int, save_success: bool) -> tuple[list[str], list[tuple[int, int]], int]:
    emu = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
    emu.mem_map(0, 0x80000)
    emu.mem_write(0xE000, raw)
    emu.mem_write(0, stack.to_bytes(4, "little") + reset.to_bytes(4, "little"))
    emu.mem_map(0x1FFF8000, 0x10000)
    emu.mem_map(0xE000E000, 0x2000)
    calls = []
    writes = []

    def on_code(uc, address, _size, _user):
        if address == symbols["ycs_prefs_write_boot_flag"]:
            calls.append("save_boot_flag")
            uc.reg_write(UC_ARM_REG_R0, int(save_success))
            uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    def on_write(uc, _access, address, _size, value, _user):
        if address == 0xE000ED0C:
            writes.append((address, value))
            uc.emu_stop()

    emu.hook_add(UC_HOOK_CODE, on_code)
    emu.hook_add(UC_HOOK_MEM_WRITE, on_write)
    emu.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    emu.reg_write(UC_ARM_REG_LR, 0x70001)
    emu.emu_start(symbols["enter_usb_update_mode"] | 1, 0x70000, count=500)
    return calls, writes, emu.reg_read(UC_ARM_REG_R0)


assert trial(0xFFFFFFFF, 0xFFFFFFFF, True) == ([], [], 0)
assert trial(0x1FFFE438, 0xE001, True) == ([], [], 0)
assert trial(0x1FFFE438, 0x00000101, False) == (["save_boot_flag"], [], 0)
calls, writes, _ = trial(0x1FFFE438, 0x00000101, True)
assert calls == ["save_boot_flag"]
assert len(writes) == 1 and writes[0][0] == 0xE000ED0C
assert writes[0][1] & 0xFFFF0004 == 0x05FA0004
print("Compiled boot entry validates vectors, requires saved flag, then resets")
