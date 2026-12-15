"""Rebuild the exact first Gen 2 image that produced a black screen.

Offline forensic helper only. It restores the pre-fix startup text in a
temporary assembler file, checks the resulting updater BIN against the hash
recorded at the time of transfer, and saves it under the ignored build dir.
It never opens a serial port or writes device flash.
"""

from __future__ import annotations

import hashlib
import shutil
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
FIRMWARE = ROOT / "firmware"
BUILD = ROOT / "build"
sys.path.insert(0, str(FIRMWARE))
sys.path.insert(0, str(ROOT / "protocol"))
from build_standalone import SOURCES  # noqa: E402
from package_image import make_image  # noqa: E402

EXPECTED_SHA256 = "c71d9ab0c65591aa554ba1c95bbcdf7987c1d3d3b271adaa4657e12bb12ea0c2"
START_MARKER = "  /* Stock reset handler and the HC32F460 platform startup both configure"
END_MARKER = "  ldr r0, =__data_load"


def main() -> None:
    for tool in ("arm-none-eabi-gcc", "arm-none-eabi-objcopy"):
        if shutil.which(tool) is None:
            raise RuntimeError(f"missing {tool}")
    BUILD.mkdir(exist_ok=True)
    startup = (FIRMWARE / "app_startup.S").read_text(encoding="utf-8")
    begin = startup.index(START_MARKER)
    end = startup.index(END_MARKER, begin)
    original = startup[:begin] + startup[end:]
    temporary_startup = BUILD / "first-flash-startup.S"
    temporary_startup.write_text(original, encoding="utf-8")
    elf = BUILD / "first-flash-failed.elf"
    payload_file = BUILD / "first-flash-failed-app.bin"
    image_file = BUILD / "first-flash-failed-updater.bin"
    command = [
        "arm-none-eabi-gcc", "-mcpu=cortex-m4", "-mthumb",
        "-mfpu=fpv4-sp-d16", "-mfloat-abi=hard", "-Os",
        "-std=c11", "-Wall", "-Wextra", "-Werror",
        "-ffreestanding", "-fno-builtin", "-nostdlib",
        "-Wl,--no-undefined", "-T", str(FIRMWARE / "app.ld"),
        str(temporary_startup),
        *(str(FIRMWARE / name) for name in SOURCES),
        "-lgcc", "-o", str(elf),
    ]
    subprocess.run(command, check=True)
    subprocess.run(["arm-none-eabi-objcopy", "-O", "binary",
                    str(elf), str(payload_file)], check=True)
    image = make_image(payload_file.read_bytes(), version=47)
    digest = hashlib.sha256(image).hexdigest()
    if digest != EXPECTED_SHA256:
        raise RuntimeError(f"first-flash image mismatch: {digest}")
    image_file.write_bytes(image)
    print(f"EXACT FAILED IMAGE REPRODUCED, NOT FOR FLASHING: {image_file}")
    print(f"size: {len(image)}; SHA-256: {digest}")


if __name__ == "__main__":
    main()
