"""Check the write-enabled reader's active-sector and recovery precedence.

Build with link_prototype.ps1 -AllowPrefFlashWrites before running this check.
No device or real flash is accessed.
"""

from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "build" / "tools"))

from unicorn import Uc, UC_ARCH_ARM, UC_MODE_THUMB
from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0
from unicorn.arm_const import UC_ARM_REG_R1, UC_ARM_REG_SP


TOOL = Path(r"C:\Program Files (x86)\GNU Arm Embedded Toolchain\10 2021.10\bin")
ELF = ROOT / "build" / "firmware" / "prototype_prefwrite.elf"
BIN = ROOT / "build" / "firmware" / "prototype_prefwrite.bin"
names = subprocess.check_output([str(TOOL / "arm-none-eabi-nm.exe"), str(ELF)],
                                text=True)
assert re.search(r"\b[tT] erase_flash$", names, re.MULTILINE), \
    "Build the write-enabled variant first"
symbols = {
    name: int(address, 16)
    for address, name in re.findall(r"^([0-9a-f]+) [TtDdBb] (\w+)$",
                                    names, re.MULTILINE)
}


def read(flash: bytes, ident: int) -> tuple[int, int]:
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
    uc.mem_map(0, 0x80000)
    uc.mem_write(0xE000, BIN.read_bytes())
    uc.mem_write(0xA000, bytes(flash))
    uc.mem_map(0x1FFF8000, 0x10000)
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    uc.reg_write(UC_ARM_REG_R0, ident)
    uc.reg_write(UC_ARM_REG_R1, 0x1FFF9000)
    uc.emu_start(symbols["ycs_prefs_read_byte"] | 1, 0x70000)
    assert uc.reg_read(UC_ARM_REG_PC) == 0x70000
    return uc.reg_read(UC_ARM_REG_R0), uc.mem_read(0x1FFF9000, 1)[0]


flash = bytearray(b"\xff" * 0x4000)
flash[0:4] = bytes.fromhex("5555aaaa")
flash[4:12] = bytes.fromhex("ff0601fd05ffffff")
flash[0x2000:0x2004] = bytes.fromhex("5555aaaa")
flash[0x2004:0x200C] = bytes.fromhex("ff0601f20affffff")
assert read(flash, 6) == (1, 5)  # Ambiguous legacy dual-active state.

flash[0:4] = b"\x00" * 4
assert read(flash, 6) == (1, 10)  # New active log wins after rollover.

flash[0x2000:0x2004] = b"\xff" * 4
assert read(flash, 6) == (1, 5)  # Retired source is recovery copy.

flash[0:4] = bytes.fromhex("5555aaaa")
assert read(flash, 6) == (1, 5)  # Uncommitted destination is ignored.
assert read(flash, 5)[0] == 0

print("Write-enabled preference reader honors active and recovery sectors")
