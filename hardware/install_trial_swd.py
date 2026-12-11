"""Guarded SWD trial install or full-state restore for the HC32F460 Tail Plug.

Default mode is offline preflight. --write enables sector flash programming
only after two full backups, the staged images, and the current live flash
have passed validation. Leave the MCU halted after verification; power-cycle
the device for the subsequent functional test.
"""

from __future__ import annotations

import argparse
import hashlib
import json
from pathlib import Path
from tempfile import TemporaryDirectory

from pyocd.core.helpers import ConnectHelper
from pyocd.flash.file_programmer import FileProgrammer

from backup_flash_swd import read_flash_ap, safe_session_options
from stage_trial import APP_START, FLASH_BYTES, ROOT, SECTOR_BYTES, plan
from verify_flash_backup import check, load_flash_image

PREF_START = 0xA000


def digest(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def first_mismatch(actual: bytes, expected: bytes) -> int:
    return next((i for i, (a, b) in enumerate(zip(actual, expected))
                 if a != b), min(len(actual), len(expected)))


def load_plan(first: Path, second: Path, elf: Path, candidate_bin: Path,
              output_dir: Path, mode: str = "trial") -> tuple[bytes, bytes, bytes, dict]:
    trial_path = output_dir / "trial-app-sectors.bin"
    restore_path = output_dir / "restore-app-sectors.bin"
    manifest_path = output_dir / "trial-manifest.json"
    if mode == "trial":
        trial, restore, manifest = plan(first, second, elf, candidate_bin)
        if trial_path.read_bytes() != trial or restore_path.read_bytes() != restore:
            raise ValueError("Staged sector images do not match validated backups and build")
        if json.loads(manifest_path.read_text(encoding="utf-8")) != manifest:
            raise ValueError("Staged manifest does not match validated backups and build")
    elif mode == "restore":
        # Restore must remain available even if the candidate build was
        # rebuilt or removed after a trial. The immutable stage and two
        # original full-flash reads are the recovery authority.
        check(first, second)
        trial = trial_path.read_bytes()
        restore = restore_path.read_bytes()
        manifest = json.loads(manifest_path.read_text(encoding="utf-8"))
        required = ("application_base", "application_bytes", "original_application_bytes",
                    "cleared_legacy_bytes", "sector_bytes", "sector_end_exclusive",
                    "sector_count", "original_full_sha256",
                    "candidate_sha256", "trial_sectors_sha256",
                    "restore_sectors_sha256", "expected_trial_full_sha256")
        if (not isinstance(manifest, dict) or
            any(key not in manifest for key in required) or
            any(type(manifest[key]) is not int for key in required[:7])):
            raise ValueError("Staged restore manifest is incomplete")
        end = manifest["sector_end_exclusive"]
        count = manifest["application_bytes"]
        if (manifest["application_base"] != APP_START or
            manifest["sector_bytes"] != SECTOR_BYTES or
            manifest["original_application_bytes"] != len(
                (ROOT / "resources" / "Tail-YCS.bin").read_bytes()) or
            manifest["cleared_legacy_bytes"] != max(
                0, manifest["original_application_bytes"] - count) or
            end <= APP_START or end > FLASH_BYTES or
            end % SECTOR_BYTES != 0 or
            manifest["sector_count"] != (end - APP_START) // SECTOR_BYTES or
            count <= 0 or count > len(trial) or
            len(trial) != end - APP_START or len(restore) != len(trial)):
            raise ValueError("Staged restore range is invalid")
    else:
        raise ValueError(f"Unknown mode: {mode}")
    original = load_flash_image(first)
    if mode == "restore":
        if (manifest["original_full_sha256"] != digest(original) or
            manifest["candidate_sha256"] != digest(trial[:count]) or
            manifest["trial_sectors_sha256"] != digest(trial) or
            manifest["restore_sectors_sha256"] != digest(restore) or
            manifest["expected_trial_full_sha256"] !=
                digest(original[:APP_START] + trial + original[end:]) or
            restore != original[APP_START:end] or
            trial[count:count + manifest["cleared_legacy_bytes"]] !=
                b"\xff" * manifest["cleared_legacy_bytes"] or
            trial[count + manifest["cleared_legacy_bytes"]:] !=
                restore[count + manifest["cleared_legacy_bytes"]:]):
            raise ValueError("Staged restore data does not match validated backups")
    return original, trial, restore, manifest


def check_memory_map(session) -> None:
    flash = session.board.target.memory_map.get_boot_memory()
    if flash is None or flash.start != 0 or flash.length != FLASH_BYTES or \
       flash.sector_size != SECTOR_BYTES:
        raise RuntimeError("Connected target flash map does not match the HC32F460xE plan")


def write_checked(probe_id: str | None, mode: str, original: bytes,
                  trial: bytes, restore: bytes, manifest: dict, output_dir: Path) -> None:
    end = manifest["sector_end_exclusive"]
    expected_trial = original[:APP_START] + trial + original[end:]
    desired = expected_trial if mode == "trial" else original
    image = output_dir / ("trial-app-sectors.bin" if mode == "trial"
                          else "restore-app-sectors.bin")

    options = safe_session_options(resume_on_disconnect=False)
    options["chip_erase"] = "sector"
    options["keep_unwritten"] = True
    options["fast_program"] = False
    session = ConnectHelper.session_with_chosen_probe(
        blocking=False, unique_id=probe_id, options=options)
    if session is None:
        raise RuntimeError("No matching SWD debug probe is connected")
    with session:
        check_memory_map(session)
        live = read_flash_ap(session)
        if len(live) != FLASH_BYTES:
            raise RuntimeError(f"Short live flash read ({len(live)} bytes); no write made")
        if mode == "trial" and live != original:
            mismatch = first_mismatch(live, original)
            raise RuntimeError(f"Live flash differs from expected trial starting state at 0x{mismatch:05X}; no write made")
        if mode == "restore":
            for start, stop in ((0, PREF_START), (end, FLASH_BYTES)):
                if live[start:stop] != original[start:stop]:
                    mismatch = next(i for i in range(start, stop)
                                    if live[i] != original[i])
                    raise RuntimeError(
                        f"Live flash outside preference and staged app sectors differs from backup at 0x{mismatch:05X}; no write made")

        print(f"Preflight verified live flash scope: SHA256 {digest(live)}", flush=True)
        if mode == "restore" and live[PREF_START:APP_START] != original[PREF_START:APP_START]:
            with TemporaryDirectory(prefix="ycs-prefs-restore-") as directory:
                prefs_image = Path(directory) / "restore-preferences.bin"
                prefs_image.write_bytes(original[PREF_START:APP_START])
                print(f"Restoring saved preferences at 0x{PREF_START:05X}, sector erase only", flush=True)
                FileProgrammer(session, chip_erase="sector", smart_flash=True,
                               trust_crc=False, keep_unwritten=True).program(
                                   str(prefs_image), base_address=PREF_START)
            session.board.target.halt()
            after_prefs = read_flash_ap(session)
            expected_after_prefs = original[:APP_START] + live[APP_START:]
            if after_prefs != expected_after_prefs:
                mismatch = first_mismatch(after_prefs, expected_after_prefs)
                raise RuntimeError(
                    f"Preference restore verification failed at 0x{mismatch:05X}; leave device halted")
        print(f"Programming {image} at 0x{APP_START:05X}, sector erase only", flush=True)
        FileProgrammer(session, chip_erase="sector", smart_flash=True,
                       trust_crc=False, keep_unwritten=True).program(
                           str(image), base_address=APP_START)
        session.board.target.halt()
        actual = read_flash_ap(session)
        if actual != desired:
            mismatch = first_mismatch(actual, desired)
            raise RuntimeError(f"Post-write full-flash verification failed at 0x{mismatch:05X}; leave device halted")
        print(f"Verified complete flash: SHA256 {digest(actual)}", flush=True)
        print("Device left halted. Disconnect SWD, then power-cycle for functional testing.")


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mode", choices=("trial", "restore"), default="trial")
    parser.add_argument("--write", action="store_true", help="Connect and program the selected sectors")
    parser.add_argument("--probe-id", help="Probe serial or unique-ID substring")
    parser.add_argument("--first", type=Path, default=ROOT / "backups" / "flash-read-1.bin")
    parser.add_argument("--second", type=Path, default=ROOT / "backups" / "flash-read-2.bin")
    parser.add_argument("--elf", type=Path, default=ROOT / "build" / "firmware" / "prototype.elf")
    parser.add_argument("--bin", type=Path, default=ROOT / "build" / "firmware" / "prototype.bin")
    parser.add_argument("--stage-dir", type=Path, default=ROOT / "build" / "trial")
    args = parser.parse_args()
    try:
        original, trial, restore, manifest = load_plan(
            args.first, args.second, args.elf, args.bin, args.stage_dir,
            args.mode)
        print(json.dumps(manifest, indent=2))
        if args.write:
            write_checked(args.probe_id, args.mode, original, trial, restore,
                          manifest, args.stage_dir)
        else:
            print("Offline preflight passed; no device connected and no flash written")
    except (OSError, RuntimeError, ValueError) as error:
        parser.exit(1, f"SWD {args.mode} stopped: {error}\n")


if __name__ == "__main__":
    main()
