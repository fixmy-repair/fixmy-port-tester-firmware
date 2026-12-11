"""Compare linked USB descriptors with the original's decompressed RAM data."""

from pathlib import Path
import re
import struct
import subprocess

ROOT = Path(__file__).resolve().parent.parent
ELF = ROOT / "build" / "firmware" / "prototype.elf"
ORIGINAL_RAM = ROOT / "recovered" / "initialized_ram.bin"
NM = Path(r"C:\Program Files (x86)\GNU Arm Embedded Toolchain\10 2021.10\bin\arm-none-eabi-nm.exe")
elf = ELF.read_bytes()
original = ORIGINAL_RAM.read_bytes()
names = subprocess.check_output([str(NM), str(ELF)], text=True)
symbols = {
    name: int(address, 16)
    for address, name in re.findall(r"^([0-9a-f]+) [TtDdBb] (\w+)$", names, re.MULTILINE)
}


def load_bytes(name: str, length: int) -> bytes:
    address = symbols[name]
    table_offset = struct.unpack_from("<I", elf, 28)[0]
    entry_size, entry_count = struct.unpack_from("<HH", elf, 42)
    for index in range(entry_count):
        kind, offset, virtual, physical, file_size, _, _, _ = struct.unpack_from(
            "<8I", elf, table_offset + index * entry_size)
        if kind == 1 and virtual <= address and address + length <= virtual + file_size:
            return elf[offset + address - virtual:offset + address - virtual + length]
    raise AssertionError(f"{name} is not in a loadable ELF segment")


device = load_bytes("usb_dev_devicedesc", 18)
language = load_bytes("USB_DEV_LangIDDesc", 4)
configuration = load_bytes("usb_dev_cdc_cfgdesc", 75)
assert device == original[0x1C:0x1C + 18], (device.hex(), original[0x1C:0x2E].hex())
assert language == original[0x2E:0x32]
assert configuration == original[0x408:0x408 + 75]
assert device == bytes.fromhex("12 01 00 02 00 00 00 40 88 2e 03 46 00 02 01 02 03 01")
assert language == bytes.fromhex("04 03 09 04")
assert configuration[2:4] == (75).to_bytes(2, "little")
print("Linked USB device, language and CDC configuration descriptors match original runtime RAM")
