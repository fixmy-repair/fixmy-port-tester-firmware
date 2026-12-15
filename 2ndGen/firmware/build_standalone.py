"""Build an OFFLINE, unverified second-generation standalone app image.

This script only writes files under 2ndGen/build. It never opens a serial
port, calls the updater, or writes device flash. The resident bootloader is
not included in the application image.
"""

from __future__ import annotations

import hashlib
import shutil
import subprocess
import sys
from pathlib import Path


HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
BUILD = ROOT / "build"
sys.path.insert(0, str(ROOT / "protocol"))
from package_image import make_image  # noqa: E402


SOURCES = (
    "gen2_app.c", "battery.c", "board_gpio.c", "buzzer.c", "clock_tree.c",
    "hdmi_page.c",
    "hdmi_pin_map.c", "key_actions.c", "keys.c", "lcd_draw.c",
    "lcd_hardware.c", "lcd_init.c", "lcd_spi_startup.c", "lcd_text.c",
    "lcd_transport.c", "lightning_page.c", "ota_efm_hc32.c",
    "ota_flash_plan.c", "ota_model.c", "ota_runtime.c", "ota_session.c",
    "presence.c", "scan_adc.c", "scan_gpio.c", "scan_model.c",
    "scan_scheduler.c", "summary_page.c", "test_flow.c", "timer4_tick.c", "type_c_page.c",
    "usart3_link.c", "usart3_startup.c",
)


def build() -> Path:
    if not (HERE / "stock_fonts.inc").exists():
        raise RuntimeError(
            "missing local stock_fonts.inc; place your own verified "
            "USBFIX_V0.4.6.bin under 2ndGen/升级固件 and run "
            "python 2ndGen/firmware/extract_fonts.py"
        )
    for tool in ("arm-none-eabi-gcc", "arm-none-eabi-objcopy",
                 "arm-none-eabi-size"):
        if shutil.which(tool) is None:
            raise RuntimeError(f"missing required GNU Arm tool: {tool}")
    BUILD.mkdir(exist_ok=True)
    elf = BUILD / "USBFIX-FixMY-gen2-unverified.elf"
    payload_path = BUILD / "USBFIX-FixMY-gen2-unverified-app.bin"
    updater_path = BUILD / "USBFIX-FixMY-gen2-v0.4.7-unverified.bin"
    command = [
        "arm-none-eabi-gcc", "-mcpu=cortex-m4", "-mthumb",
        "-mfpu=fpv4-sp-d16", "-mfloat-abi=hard", "-Os",
        "-std=c11", "-Wall", "-Wextra", "-Werror",
        "-ffreestanding", "-fno-builtin", "-nostdlib",
        "-Wl,--no-undefined", "-T", str(HERE / "app.ld"),
        str(HERE / "app_startup.S"),
        *(str(HERE / name) for name in SOURCES),
        "-lgcc", "-o", str(elf),
    ]
    subprocess.run(command, check=True)
    subprocess.run(["arm-none-eabi-objcopy", "-O", "binary",
                    str(elf), str(payload_path)], check=True)
    payload = payload_path.read_bytes()
    image = make_image(payload, version=47)
    updater_path.write_bytes(image)
    subprocess.run(["arm-none-eabi-size", str(elf)], check=True)
    print(f"OFFLINE, UNVERIFIED: {updater_path}")
    print(f"application bytes: {len(payload)}; updater bytes: {len(image)}")
    print(f"SHA-256: {hashlib.sha256(image).hexdigest()}")
    return updater_path


if __name__ == "__main__":
    build()
