"""Exercise compiled CDC transmit callbacks without touching the device."""

from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "build" / "tools"))
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_THUMB  # noqa: E402
from unicorn.arm_const import (  # noqa: E402
    UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_R1,
    UC_ARM_REG_R2, UC_ARM_REG_R3, UC_ARM_REG_SP,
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
transfers: list[tuple[int, bytes]] = []


def transmit_stub(uc: Uc, address: int, size: int, user_data: object) -> None:
    if address != symbols["usb_deveptx"]:
        return
    endpoint = uc.reg_read(UC_ARM_REG_R1)
    pointer = uc.reg_read(UC_ARM_REG_R2)
    length = uc.reg_read(UC_ARM_REG_R3)
    transfers.append((endpoint, bytes(uc.mem_read(pointer, length)) if length else b""))
    uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))


uc.hook_add(UC_HOOK_CODE, transmit_stub)


def call(name: str, *args: int) -> int:
    uc.reg_write(UC_ARM_REG_SP, 0x1FFFE000)
    uc.reg_write(UC_ARM_REG_LR, 0x70001)
    for register, value in zip((UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2), args):
        uc.reg_write(register, value)
    uc.emu_start(symbols[name] | 1, 0x70000, count=200000)
    if uc.reg_read(UC_ARM_REG_PC) != 0x70000:
        raise AssertionError(f"{name} did not return")
    return uc.reg_read(UC_ARM_REG_R0)


payload = bytes(range(100))
source = 0x1FFFB000
uc.mem_write(source, payload)
assert call("ycs_usb_send", source, len(payload)) == len(payload)
call("process_asynchdata_uart2usb", 0)
assert [len(data) for _, data in transfers] == [63]
call("usb_dev_cdc_datain", 0, 2)
assert [len(data) for _, data in transfers] == [63, 37]
call("usb_dev_cdc_datain", 0, 2)
assert all(endpoint == 0x82 for endpoint, _ in transfers)
assert b"".join(data for _, data in transfers) == payload
assert int.from_bytes(uc.mem_read(symbols["USB_Tx_State"], 1), "little") == 0

# The vendor IN-complete callback can leave the read pointer at exactly 2048
# until the next SOF. The producer must interpret that as index zero even if
# another response is queued before the SOF runs.
for name in ("APP_Rx_ptr_in", "APP_Rx_ptr_out"):
    uc.mem_write(symbols[name], (2047).to_bytes(4, "little"))
transfers.clear()
uc.mem_write(source, b"A")
assert call("ycs_usb_send", source, 1) == 1
call("process_asynchdata_uart2usb", 0)
call("usb_dev_cdc_datain", 0, 2)
assert transfers == [(0x82, b"A")]
assert int.from_bytes(uc.mem_read(symbols["APP_Rx_ptr_out"], 4), "little") == 2048

uc.mem_write(source, b"B" * 2048)
assert call("ycs_usb_send", source, 2048) == 2047
transfers.clear()
call("process_asynchdata_uart2usb", 0)
for _ in range(40):
    if uc.mem_read(symbols["USB_Tx_State"], 1) == b"\x00":
        break
    call("usb_dev_cdc_datain", 0, 2)
else:
    raise AssertionError("CDC transmit did not finish")
assert b"".join(data for _, data in transfers) == b"B" * 2047

print("Compiled CDC transmit passed: 63+37 packet split and ring wrap boundary")
