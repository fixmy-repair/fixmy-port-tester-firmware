"""Feed real update frames through the compiled USB parser and app loop."""

from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "build" / "tools"))
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_MCLASS, UC_MODE_THUMB  # noqa: E402
from unicorn.arm_const import (  # noqa: E402
    UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_SP,
)

tool = Path(r"C:\Program Files (x86)\GNU Arm Embedded Toolchain\10 2021.10\bin")
elf = ROOT / "build" / "firmware" / "prototype.elf"
bin_data = (ROOT / "build" / "firmware" / "prototype.bin").read_bytes()
names = subprocess.check_output([str(tool / "arm-none-eabi-nm.exe"), str(elf)], text=True)
symbols = {
    name: int(address, 16)
    for address, name in re.findall(r"^([0-9a-f]+) [Tt] (\w+)$", names, re.MULTILINE)
}
disassembly = subprocess.check_output(
    [str(tool / "arm-none-eabi-objdump.exe"), "-d", "--disassemble=ycs_app_main", str(elf)],
    text=True,
)
stubs = {
    int(address, 16): name
    for address, name in re.findall(r"\bbl\s+([0-9a-f]+) <(\w+)>", disassembly)
}


def dispatch(packet: bytes) -> tuple[int, list[bytes]]:
    emu = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
    emu.mem_map(0, 0x80000)
    emu.mem_write(0xE000, bin_data)
    emu.mem_map(0x1FFF8000, 0x10000)
    emu.mem_map(0xE000E000, 0x2000)
    emu.mem_write(0xE000ED88, (0x00F00000).to_bytes(4, "little"))
    emu.mem_write(0x1FFFB000, packet)

    def call(name: str, *arguments: int) -> None:
        emu.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
        emu.reg_write(UC_ARM_REG_LR, 0x70001)
        for register, value in zip((UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2), arguments):
            emu.reg_write(register, value)
        emu.emu_start(symbols[name] | 1, 0x70000, count=200000)
        assert emu.reg_read(UC_ARM_REG_PC) == 0x70000

    call("vcp_init")
    call("vcp_rxdata", 0x1FFFB000, len(packet))
    boot_calls = 0
    replies = []

    def hook(uc, address, _size, _user):
        nonlocal boot_calls
        name = stubs.get(address)
        if name is None or name in ("ycs_usb_take", "ycs_stream_feed",
                                     "ycs_frame_encode"):
            return
        if name == "ycs_timer_take_telemetry":
            uc.reg_write(UC_ARM_REG_PC, 0x70000)
            return
        result = 0
        if name == "ycs_menu_connector_state":
            result = 3
        elif name == "enter_usb_update_mode":
            boot_calls += 1
            result = 0  # Simulate a missing boot vector or failed flag write.
        elif name == "ycs_usb_send":
            replies.append(bytes(uc.mem_read(uc.reg_read(UC_ARM_REG_R0),
                                             uc.reg_read(UC_ARM_REG_R1))))
        elif name in ("ycs_power_monitor_sample", "ycs_temperature_init"):
            result = 0xFFFFFFFF
        uc.reg_write(UC_ARM_REG_R0, result)
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    emu.hook_add(UC_HOOK_CODE, hook)
    emu.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    emu.reg_write(UC_ARM_REG_LR, 0x70001)
    emu.emu_start(symbols["ycs_app_main"] | 1, 0x70000, count=100000)
    return boot_calls, replies


assert dispatch(bytes.fromhex("da 01 00 04 02 00 00 00 00")) == (
    1, [bytes.fromhex("da 01 00 04 02 00 01 4e 4e")],
)
assert dispatch(bytes.fromhex("da 01 00 04 03 00 00 00 00")) == (0, [])
assert dispatch(bytes.fromhex("da 01 00 04 02 00 00 01 01")) == (0, [])
print("Compiled USB app routes only the valid boot-entry frame and rejects on failure")
