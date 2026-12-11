"""Check USB telemetry enable and Supply Monitor gating in the linked loop."""

from __future__ import annotations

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
assembly = subprocess.check_output(
    [str(TOOL / "arm-none-eabi-objdump.exe"), "-d", "--disassemble=ycs_app_main", str(ELF)],
    text=True,
)
stubs = {
    int(address, 16): name
    for address, name in re.findall(r"\bbl\s+([0-9a-f]+) <(\w+)>", assembly)
}


def run_frame(enable: bool, monitor: bool) -> tuple[list[bytes], int]:
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
    uc.mem_map(0, 0x80000)
    uc.mem_write(0xE000, BIN.read_bytes())
    uc.mem_map(0x1FFF8000, 0x10000)
    uc.mem_map(0xE000E000, 0x2000)
    uc.mem_write(0xE000ED88, (0x00F00000).to_bytes(4, "little"))
    uc.mem_write(symbols["ycs_probe_bus_v"], struct.pack("<f", 4.948))
    uc.mem_write(symbols["ycs_probe_current_a"], struct.pack("<f", 0.174))
    sent: list[bytes] = []
    turns = 0
    frames = 0

    def call(name: str, *args: int) -> None:
        uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
        uc.reg_write(UC_ARM_REG_LR, 0x70001)
        for register, value in zip((UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2), args):
            uc.reg_write(register, value)
        uc.emu_start(symbols[name] | 1, 0x70000, count=200000)
        assert uc.reg_read(UC_ARM_REG_PC) == 0x70000

    payload = 0 if enable else 1
    packet = bytes((0xDA, 1, 0, 4, 5, 0, 0, payload, payload))
    uc.mem_write(0x1FFFB000, packet)
    call("vcp_init")
    call("vcp_rxdata", 0x1FFFB000, len(packet))

    def hook(emu: Uc, address: int, _size: int, _user: object) -> None:
        nonlocal turns, frames
        if address == symbols["ycs_usb_send"]:
            pointer = emu.reg_read(UC_ARM_REG_R0)
            length = emu.reg_read(UC_ARM_REG_R1)
            sent.append(bytes(emu.mem_read(pointer, length)))
            emu.reg_write(UC_ARM_REG_R0, 1)
            emu.reg_write(UC_ARM_REG_PC, emu.reg_read(UC_ARM_REG_LR))
            return
        name = stubs.get(address)
        if name is None or name == "send_monitor_sample":
            return
        if name in ("ycs_usb_take", "ycs_stream_feed"):
            if name == "ycs_stream_feed":
                frames += 1
            return
        if name == "ycs_timer_take_refresh":
            turns += 1
            if turns == 2:
                emu.reg_write(UC_ARM_REG_PC, 0x70000)
                return
        result = 0
        if name == "ycs_menu_monitor_active":
            result = int(monitor)
        elif name == "ycs_menu_connector_state":
            result = 3
        elif name == "ycs_timer_take_telemetry":
            result = 1
        elif name in ("ycs_power_monitor_sample", "ycs_temperature_init",
                      "ycs_lcd_bus_init"):
            result = 0xFFFFFFFF
        emu.reg_write(UC_ARM_REG_R0, result)
        emu.reg_write(UC_ARM_REG_PC, emu.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook)
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    uc.emu_start(symbols["ycs_app_main"] | 1, 0x70000, count=250000)
    assert uc.reg_read(UC_ARM_REG_PC) == 0x70000 and turns == 2
    return sent, frames


active, fed = run_frame(True, True)
assert fed == 9
assert active == [bytes.fromhex("da0800040500008d000006cc00001354")], active
disabled, fed = run_frame(False, True)
assert fed == 9 and disabled == []
off_page, fed = run_frame(True, False)
assert fed == 9 and off_page == []
print("Compiled USB parser, monitor gate, and telemetry frame matched original behavior")
