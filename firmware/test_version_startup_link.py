"""Check the startup version migration is linked only in the gated image."""

from __future__ import annotations

import re
import subprocess
from pathlib import Path


ROOT = Path(__file__).resolve().parent.parent
OBJDUMP = Path(
    r"C:\Program Files (x86)\GNU Arm Embedded Toolchain\10 2021.10"
    r"\bin\arm-none-eabi-objdump.exe"
)
NM = OBJDUMP.with_name("arm-none-eabi-nm.exe")


def linked_symbols(name: str) -> set[str]:
    elf = ROOT / "build" / "firmware" / f"{name}.elf"
    listing = subprocess.check_output([str(NM), str(elf)], text=True)
    return set(re.findall(r"(?m)^[0-9a-f]+ [A-Za-z] (\S+)$", listing))


def main_calls(name: str) -> list[str]:
    elf = ROOT / "build" / "firmware" / f"{name}.elf"
    disassembly = subprocess.check_output([str(OBJDUMP), "-d", str(elf)], text=True)
    start = re.search(r"(?m)^[0-9a-f]+ <ycs_app_main>:$", disassembly)
    assert start, name
    end = re.search(r"(?m)^[0-9a-f]+ <[^>]+>:$", disassembly[start.end():])
    assert end, name
    body = disassembly[start.end():start.end() + end.start()]
    return re.findall(r"\bbl\s+[0-9a-f]+\s+<([^>]+)>", body)


default = main_calls("prototype")
enabled = main_calls("prototype_prefwrite")
version_calls = (
    "ycs_prefs_version_needs_update",
    "ycs_prefs_write_version",
    "ycs_prefs_read_version",
    "ycs_menu_set_display_version",
)
assert all(name not in default for name in version_calls)
assert all(name in enabled for name in version_calls)
ordered = [
    "ycs_menu_draw_splash", "ycs_menu_draw", "ycs_power_beep",
    *version_calls, "ycs_adc_enable_averaging",
]
positions = [enabled.index(name) for name in ordered]
assert positions == sorted(positions), list(zip(ordered, positions))
default_symbols = linked_symbols("prototype")
enabled_symbols = linked_symbols("prototype_prefwrite")
boot_mutators = {"EFM_Program", "EFM_SectorErase", "EFM_FWMC_Cmd",
                 "ycs_prefs_write_boot_flag"}
assert boot_mutators <= default_symbols, boot_mutators - default_symbols
assert boot_mutators <= enabled_symbols, boot_mutators - enabled_symbols
assert "ycs_prefs_write_version" not in default_symbols
assert "ycs_prefs_write_version" in enabled_symbols
print("USB boot flag writer linked; menu version migration remains gated")
