"""Rebuild the exact first Gen 2 image that produced a black screen.

Offline forensic helper only. It extracts the original source from the pinned
Git commit, verifies the BIN hash recorded at transfer, and writes only under
the ignored build directory. It never opens a port or writes device flash.
"""

from __future__ import annotations

import ast
import hashlib
import shutil
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
FIRMWARE = ROOT / "firmware"
BUILD = ROOT / "build"
sys.path.insert(0, str(ROOT / "protocol"))
from package_image import make_image  # noqa: E402

EXPECTED_SHA256 = "c71d9ab0c65591aa554ba1c95bbcdf7987c1d3d3b271adaa4657e12bb12ea0c2"
SOURCE_COMMIT = "d05b186"
REPO = ROOT.parent
START_MARKER = "  /* Stock reset handler and the HC32F460 platform startup both configure"
END_MARKER = "  ldr r0, =__data_load"


def historical_source(path: str) -> bytes:
    return subprocess.check_output(
        ["git", "show", f"{SOURCE_COMMIT}:{path}"], cwd=REPO)


def historical_sources() -> tuple[str, ...]:
    source = historical_source("2ndGen/firmware/build_standalone.py")
    tree = ast.parse(source.decode("utf-8"))
    for node in tree.body:
        if isinstance(node, ast.Assign) and any(
            isinstance(target, ast.Name) and target.id == "SOURCES"
            for target in node.targets
        ):
            return ast.literal_eval(node.value)
    raise RuntimeError("historical build script has no SOURCES tuple")


def main() -> None:
    for tool in ("git", "arm-none-eabi-gcc", "arm-none-eabi-objcopy"):
        if shutil.which(tool) is None:
            raise RuntimeError(f"missing {tool}")
    BUILD.mkdir(exist_ok=True)
    source_dir = BUILD / "first-flash-source"
    source_dir.mkdir(exist_ok=True)
    names = historical_sources()
    historical_files = set(names) | {"app_startup.S", "app.ld"}
    tree = subprocess.check_output(
        ["git", "ls-tree", "-r", "--name-only", SOURCE_COMMIT,
         "--", "2ndGen/firmware"], cwd=REPO, text=True).splitlines()
    historical_files.update(Path(path).name for path in tree
                            if path.endswith(".h"))
    for name in sorted(historical_files):
        (source_dir / name).write_bytes(
            historical_source(f"2ndGen/firmware/{name}"))
    # The first repository commit already included the SRAM fix made after
    # the failed transfer. Remove that one block to recreate the sent bytes.
    startup_path = source_dir / "app_startup.S"
    startup = startup_path.read_text(encoding="utf-8")
    begin = startup.index(START_MARKER)
    end = startup.index(END_MARKER, begin)
    startup_path.write_text(startup[:begin] + startup[end:], encoding="utf-8")
    fonts = FIRMWARE / "stock_fonts.inc"
    if not fonts.exists():
        raise RuntimeError("extract stock_fonts.inc from the verified stock BIN first")
    shutil.copyfile(fonts, source_dir / fonts.name)
    elf = BUILD / "first-flash-failed.elf"
    payload_file = BUILD / "first-flash-failed-app.bin"
    image_file = BUILD / "first-flash-failed-updater.bin"
    command = [
        "arm-none-eabi-gcc", "-mcpu=cortex-m4", "-mthumb",
        "-mfpu=fpv4-sp-d16", "-mfloat-abi=hard", "-Os",
        "-std=c11", "-Wall", "-Wextra", "-Werror",
        "-ffreestanding", "-fno-builtin", "-nostdlib",
        "-Wl,--no-undefined", "-T", str(source_dir / "app.ld"),
        str(source_dir / "app_startup.S"),
        *(str(source_dir / name) for name in names),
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
