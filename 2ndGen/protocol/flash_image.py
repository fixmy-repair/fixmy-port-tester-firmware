"""Second-generation serial updater with explicit, validated flash mode.

The resident bootloader has not been dumped. This tool uses the stock app's
staging commands and never addresses the bootloader region directly. Do not
use the unverified HDMI probe image until hardware recovery is established.
"""

from __future__ import annotations

import argparse
import hashlib
import sys
import time
from pathlib import Path
from typing import Callable

from ota_plan import F0, F2, F3, F4, F5, packet_plan, validate_image
from ota_protocol import CMD_TEST, START, crc16, packet


ACK_OK = {F0: 0x80, 0xF1: 0x80, F2: 0x82, F3: 0x80, F4: 0x80, F5: 0x80}


def read_ack(link: object, command: int, timeout: float) -> int:
    """Read a complete CRC-checked response, ignoring unrelated UART bytes."""
    deadline = time.monotonic() + timeout
    pending = bytearray()
    while time.monotonic() < deadline:
        incoming = link.read(1)
        if not incoming:
            continue
        pending.extend(incoming)
        # Inspect every possible start: an incomplete damaged frame may
        # contain a complete ACK before its advertised length is reached.
        for offset, byte in enumerate(pending):
            if byte != START or len(pending) - offset < 4:
                continue
            length = pending[offset + 3] + 6
            if len(pending) - offset < length:
                continue
            frame = pending[offset:offset + length]
            if int.from_bytes(frame[-2:], "little") == crc16(frame[:-2], frame[1]):
                if frame[1] == command:
                    return frame[2]
                del pending[:offset + length]
                break
        if len(pending) > 261:
            del pending[:-261]
    raise TimeoutError(f"no valid F{command & 0xF:X} acknowledgement")


def send_checked(link: object, request: bytes, timeout: float) -> int:
    command = request[1]
    if link.write(request) != len(request):
        raise IOError(f"short serial write for command 0x{command:02X}")
    status = read_ack(link, command, timeout)
    expected = 0 if command == CMD_TEST else ACK_OK[command]
    if status != expected:
        raise RuntimeError(
            f"command 0x{command:02X} rejected: status 0x{status:02X}, "
            f"expected 0x{expected:02X}"
        )
    return status


def flash(link: object, image: bytes, progress: Callable[[int, int], None] | None = None) -> None:
    """Stage and commit a validated image; never send F5 after a failed F4."""
    frames = packet_plan(image)
    send_checked(link, packet(CMD_TEST), 3.0)
    total = len(frames)
    for number, request in enumerate(frames, 1):
        command = request[1]
        timeout = 45.0 if command in (F0, F4) else 8.0
        send_checked(link, request, timeout)
        if progress is not None:
            progress(number, total)


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("image", type=Path, help="second-generation updater BIN")
    parser.add_argument("--port", help="tester serial port, such as COM19")
    parser.add_argument("--flash", action="store_true", help="transmit the update")
    args = parser.parse_args()
    image = args.image.read_bytes()
    validate_image(image)
    frames = packet_plan(image)
    digest = hashlib.sha256(image).hexdigest()
    print(f"image: {args.image} ({len(image)} bytes, SHA-256 {digest})")
    print(f"packet count: {len(frames)}; application base: 0x5000")
    if not args.flash:
        print("DRY RUN: no serial port opened or flash changed")
        return
    if not args.port:
        parser.error("--port is required with --flash")
    import serial

    def report(current: int, total: int) -> None:
        if current in (1, 2, 3, total - 1, total) or current % 32 == 0:
            print(f"acknowledged {current}/{total}", flush=True)

    with serial.Serial(args.port, baudrate=1_000_000, timeout=0.2,
                       write_timeout=3.0) as link:
        link.reset_input_buffer()
        flash(link, image, report)
    print("F5 acknowledged; verify the tester boots and retests on hardware")


if __name__ == "__main__":
    try:
        main()
    except (OSError, TimeoutError, RuntimeError, ValueError) as error:
        print(f"update stopped: {error}", file=sys.stderr)
        raise SystemExit(1)
