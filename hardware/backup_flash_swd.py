"""Read the connected HC32F460's entire flash twice over SWD.

Uses MEM-AP reads directly. No flash algorithm, erase, unlock, or programming
API is called. The target is halted during each read and resumed on disconnect.
Run this only after the board's SWD pad routing and VTref have been verified.
"""

from __future__ import annotations

import argparse
from pathlib import Path
import struct
import sys

from pyocd.core.helpers import ConnectHelper
from pyocd.coresight.ap import MEM_AP

from verify_flash_backup import APP_START, FLASH_BYTES, SRAM_END, SRAM_START, check


ROOT = Path(__file__).resolve().parent.parent
USER_SCRIPT = Path(__file__).with_name("noop_pyocd_user.py")
BLOCK_SIZE = 4096


def safe_session_options(resume_on_disconnect: bool) -> dict:
    return {
        "target_override": "hc32f460xe",
        "auto_unlock": False,
        "no_config": True,
        "user_script": str(USER_SCRIPT),
        "connect_mode": "halt",
        "resume_on_disconnect": resume_on_disconnect,
        "cache.enable_memory": False,
        "cache.read_code_from_elf": False,
        "frequency": 1_000_000,
    }


def read_flash_ap(session) -> bytes:
    data = bytearray()
    aps = sorted((ap for ap in session.board.target.aps.values()
                  if isinstance(ap, MEM_AP)), key=lambda ap: ap.address)
    if not aps:
        raise RuntimeError("Target has no memory access port")
    ap = aps[0]
    for address in range(0, FLASH_BYTES, BLOCK_SIZE):
        size = min(BLOCK_SIZE, FLASH_BYTES - address)
        block = bytes(ap.read_memory_block8(address, size))
        if len(block) != size:
            raise RuntimeError(f"Short SWD read at 0x{address:05X}")
        data.extend(block)
    return bytes(data)


def read_once(probe_id: str | None) -> bytes:
    session = ConnectHelper.session_with_chosen_probe(
        blocking=False,
        unique_id=probe_id,
        options=safe_session_options(resume_on_disconnect=True),
    )
    if session is None:
        raise RuntimeError("No matching SWD debug probe is connected")
    with session:
        return read_flash_ap(session)


def plausible_vectors(flash: bytes) -> None:
    if len(flash) != FLASH_BYTES:
        raise ValueError(f"Expected {FLASH_BYTES} flash bytes, got {len(flash)}")
    stack, reset = struct.unpack_from("<II", flash)
    if not (SRAM_START <= stack <= SRAM_END and stack % 8 == 0):
        raise ValueError(f"Implausible bootloader stack vector: 0x{stack:08X}")
    if not (reset & 1 and 0 < (reset & ~1) < APP_START):
        raise ValueError(f"Implausible bootloader reset vector: 0x{reset:08X}")


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--probe-id", help="Probe serial or unique-ID substring")
    parser.add_argument("--output-dir", type=Path, default=ROOT / "backups")
    args = parser.parse_args()
    first = args.output_dir / "flash-read-1.bin"
    second = args.output_dir / "flash-read-2.bin"
    if first.exists() or second.exists():
        parser.error("Backup files already exist; choose a new output directory")

    for index, path in ((1, first), (2, second)):
        print(f"SWD flash read {index}/2", flush=True)
        flash = read_once(args.probe_id)
        plausible_vectors(flash)
        args.output_dir.mkdir(parents=True, exist_ok=True)
        with path.open("xb") as output:
            output.write(flash)
        print(f"Saved {path} ({len(flash)} bytes)", flush=True)

    check(first, second)


if __name__ == "__main__":
    try:
        main()
    except (OSError, RuntimeError, ValueError) as error:
        print(f"Backup stopped: {error}", file=sys.stderr)
        raise SystemExit(1) from error
