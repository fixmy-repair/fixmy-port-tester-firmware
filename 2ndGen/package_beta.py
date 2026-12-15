"""Build a local Gen2 BIN and self-contained Windows GUI flasher bundle."""

from __future__ import annotations

import hashlib
import json
import shutil
import subprocess
import sys
import zipfile
from pathlib import Path

from firmware.build_standalone import build


ROOT = Path(__file__).resolve().parent
OUTPUT = ROOT / "build" / "friend-beta-v0.4.7"
ZIP = ROOT / "build" / "FixMY-Gen2-Beta-v0.4.7.zip"
IMAGE_NAME = "USBFIX-FixMY-gen2-v0.4.7-unverified.bin"
EXE_NAME = "FixMY-Gen2-Flasher.exe"


def main() -> None:
    if sys.platform != "win32":
        raise RuntimeError("the executable must be built on Windows")
    image_path = build()
    OUTPUT.mkdir(parents=True, exist_ok=True)
    image = image_path.read_bytes()
    if image_path.name != IMAGE_NAME:
        raise RuntimeError("builder returned an unexpected image name")
    shutil.copyfile(image_path, OUTPUT / IMAGE_NAME)
    manifest = {
        "device": "YCS second-generation tail tester",
        "firmware_version": "0.4.7-beta",
        "hardware_verified": False,
        "image_file": IMAGE_NAME,
        "image_bytes": len(image),
        "image_sha256": hashlib.sha256(image).hexdigest(),
        "application_base": "0x5000",
    }
    (OUTPUT / "image-manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    shutil.copyfile(ROOT / "FRIEND-BETA-README.txt", OUTPUT / "README.txt")
    subprocess.run([
        sys.executable, "-m", "PyInstaller", "--noconfirm", "--onefile",
        "--windowed", "--name", "FixMY-Gen2-Flasher",
        "--distpath", str(OUTPUT),
        "--workpath", str(ROOT / "build" / "pyinstaller-work"),
        "--specpath", str(ROOT / "build"),
        str(ROOT / "protocol" / "windows_flasher.py"),
    ], check=True)
    if not (OUTPUT / EXE_NAME).is_file():
        raise RuntimeError("PyInstaller did not produce the flasher")
    report_path = ROOT / "build" / "flasher-self-test.json"
    subprocess.run([str(OUTPUT / EXE_NAME), "--self-test-file", str(report_path)],
                   check=True)
    report = json.loads(report_path.read_text(encoding="utf-8"))
    if not report.get("ok") or report.get("image_sha256") != manifest["image_sha256"]:
        raise RuntimeError("packaged EXE rejected its companion BIN")
    with zipfile.ZipFile(ZIP, "w", compression=zipfile.ZIP_DEFLATED) as archive:
        for name in ("README.txt", "image-manifest.json", IMAGE_NAME, EXE_NAME):
            archive.write(OUTPUT / name, name)
    print(f"ZIP: {ZIP}")
    print(f"SHA-256 BIN: {manifest['image_sha256']}")
    print(f"SHA-256 ZIP: {hashlib.sha256(ZIP.read_bytes()).hexdigest()}")


if __name__ == "__main__":
    main()
