"""Prepare sector-scoped trial and restore images from verified flash backups.

This is an offline operation. It neither connects to the board nor writes
flash. It requires two identical full-flash reads matching Tail-YCS.bin.
"""

from __future__ import annotations

import argparse
import hashlib
import json
from pathlib import Path
import re
import subprocess
import sys

from verify_flash_backup import APP_START, FLASH_BYTES, ORIGINAL_APP, check, load_flash_image


ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "firmware"))
from verify_image import verify as verify_application_image  # noqa: E402


SECTOR_BYTES = 0x2000
OBJDUMP = Path(
    r"C:\Program Files (x86)\GNU Arm Embedded Toolchain\10 2021.10"
    r"\bin\arm-none-eabi-objdump.exe"
)


def digest(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def tail_literals(listing: str, candidate_end: int,
                  original_end: int) -> list[tuple[int, int]]:
    """Find mapped code literal words into the old app bytes to be erased."""
    references = []
    for match in re.finditer(
        r"(?m)^\s*([0-9a-f]+):\s+[0-9a-f]{8}\s+\.word\s+0x([0-9a-f]+)",
        listing, re.IGNORECASE,
    ):
        address, value = (int(part, 16) for part in match.groups())
        if candidate_end <= (value & ~1) < original_end:
            references.append((address, value))
    return references


def check_cleared_tail_references(elf: Path, candidate_end: int,
                                  original_end: int) -> None:
    if candidate_end >= original_end:
        return
    listing = subprocess.check_output([str(OBJDUMP), "-d", str(elf)], text=True)
    references = tail_literals(listing, candidate_end, original_end)
    if references:
        source, target = references[0]
        raise ValueError(
            f"Candidate literal at 0x{source:05X} points into erased old app tail at 0x{target:05X}"
        )


def plan(first: Path, second: Path, elf: Path, candidate_bin: Path) -> tuple[bytes, bytes, dict]:
    check(first, second)
    verify_application_image(elf, candidate_bin, OBJDUMP)
    original = load_flash_image(first)
    candidate = candidate_bin.read_bytes()
    original_app_bytes = len(ORIGINAL_APP.read_bytes())
    check_cleared_tail_references(
        elf, APP_START + len(candidate), APP_START + original_app_bytes)
    if APP_START % SECTOR_BYTES:
        raise ValueError("Application base is not sector aligned")
    app_end = APP_START + max(len(candidate), original_app_bytes)
    end = (app_end + SECTOR_BYTES - 1) // SECTOR_BYTES * SECTOR_BYTES
    if end > FLASH_BYTES:
        raise ValueError("Trial image extends past flash")

    restore = original[APP_START:end]
    # Do not leave executable fragments from the old application behind a
    # shorter replacement. Preserve unknown data after the supplied image in
    # the last touched sector until the real full backup can be inspected.
    cleared_legacy_bytes = max(0, original_app_bytes - len(candidate))
    trial = (candidate + b"\xff" * cleared_legacy_bytes +
             restore[len(candidate) + cleared_legacy_bytes:])
    expected_full = original[:APP_START] + trial + original[end:]
    if expected_full[:APP_START] != original[:APP_START] or expected_full[end:] != original[end:]:
        raise AssertionError("Trial changed flash outside selected application sectors")

    manifest = {
        "application_base": APP_START,
        "application_bytes": len(candidate),
        "original_application_bytes": original_app_bytes,
        "cleared_legacy_bytes": cleared_legacy_bytes,
        "sector_bytes": SECTOR_BYTES,
        "sector_end_exclusive": end,
        "sector_count": (end - APP_START) // SECTOR_BYTES,
        "original_full_sha256": digest(original),
        "candidate_sha256": digest(candidate),
        "trial_sectors_sha256": digest(trial),
        "restore_sectors_sha256": digest(restore),
        "expected_trial_full_sha256": digest(expected_full),
    }
    return trial, restore, manifest


def stage(first: Path, second: Path, elf: Path, candidate_bin: Path, output_dir: Path) -> dict:
    trial_path = output_dir / "trial-app-sectors.bin"
    restore_path = output_dir / "restore-app-sectors.bin"
    manifest_path = output_dir / "trial-manifest.json"
    if any(path.exists() for path in (trial_path, restore_path, manifest_path)):
        raise ValueError("Trial files already exist; choose a new output directory")
    trial, restore, manifest = plan(first, second, elf, candidate_bin)
    output_dir.mkdir(parents=True, exist_ok=True)
    with trial_path.open("xb") as file:
        file.write(trial)
    with restore_path.open("xb") as file:
        file.write(restore)
    with manifest_path.open("x", encoding="utf-8") as file:
        json.dump(manifest, file, indent=2)
        file.write("\n")
    return manifest


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--first", type=Path, default=ROOT / "backups" / "flash-read-1.bin")
    parser.add_argument("--second", type=Path, default=ROOT / "backups" / "flash-read-2.bin")
    parser.add_argument("--elf", type=Path, default=ROOT / "build" / "firmware" / "prototype.elf")
    parser.add_argument("--bin", type=Path, default=ROOT / "build" / "firmware" / "prototype.bin")
    parser.add_argument("--output-dir", type=Path, default=ROOT / "build" / "trial")
    args = parser.parse_args()
    try:
        manifest = stage(args.first, args.second, args.elf, args.bin, args.output_dir)
    except (OSError, ValueError) as error:
        parser.exit(1, f"Trial staging failed: {error}\n")
    print(json.dumps(manifest, indent=2))
    print(f"Saved trial and restore sectors in {args.output_dir}")
    print("No device was connected and no flash was written")


if __name__ == "__main__":
    main()
