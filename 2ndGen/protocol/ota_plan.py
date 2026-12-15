"""Reconstruct the vendor updater's packet sequence without opening a port.

The output is a dry-run plan. In particular, F0 would erase staging flash if
transmitted. F5 must only follow an F4 success ACK; a failed F4 may still set
the app's boot-record-ready flag. This module never transmits packets.
"""

from __future__ import annotations

import argparse
import hashlib
import struct
from pathlib import Path

from ota_protocol import IMAGE_DESCRIPTOR, image_crc32, packet, staged_image_crc16
from package_image import APP_BASE, MAX_APP_SIZE


CHUNK = 200
F0, F1, F2, F3, F4, F5 = range(0xF0, 0xF6)


def validate_image(image: bytes) -> bytes:
    if len(image) < 0x300 + IMAGE_DESCRIPTOR.size:
        raise ValueError("image is too short")
    payload, descriptor = image[:-16], image[-16:]
    kind, version, hardware, reserved, size, crc, checksum = (
        IMAGE_DESCRIPTOR.unpack(descriptor)
    )
    if (kind, hardware, reserved) != (21, 0, 0):
        raise ValueError("unexpected second-generation image descriptor")
    if not 0 <= version <= 255 or size != len(payload):
        raise ValueError("image size or version is invalid")
    if len(payload) > MAX_APP_SIZE:
        raise ValueError("application reaches the updater staging address")
    stack, reset = struct.unpack_from("<II", payload)
    if not (0x20000000 <= stack < 0x20080000 and stack % 8 == 0):
        raise ValueError("invalid application stack vector")
    if not (reset & 1 and APP_BASE <= (reset & ~1) < APP_BASE + len(payload)):
        raise ValueError("invalid application reset vector")
    if crc != image_crc32(payload) or checksum != sum(payload) & 0xffffffff:
        raise ValueError("payload checksum mismatch")
    return payload


def packet_plan(image: bytes) -> list[bytes]:
    payload = validate_image(image)
    if len(payload) <= CHUNK:
        raise ValueError("vendor sequence requires a complete first F3 packet")
    frames = [
        packet(F0, 0x5A),
        packet(F1),
        packet(F2, 0x5A, image[-16:]),
    ]
    for index, offset in enumerate(range(0, len(payload), CHUNK)):
        chunk = payload[offset:offset + CHUNK]
        is_final = offset + CHUNK >= len(payload)
        frames.append(packet(F4, 0xA5, chunk) if is_final
                      else packet(F3, index & 0xff, chunk))
    frames.append(packet(F5, 0xA5))
    return frames


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("image", type=Path)
    args = parser.parse_args()
    image = args.image.read_bytes()
    frames = packet_plan(image)
    kinds: dict[int, int] = {}
    for frame in frames:
        kinds[frame[1]] = kinds.get(frame[1], 0) + 1
    print(f"DRY RUN ONLY: {args.image}")
    print(f"image SHA-256: {hashlib.sha256(image).hexdigest()}")
    print(f"payload: {len(image) - 16} bytes; packets: {len(frames)}")
    print("commands: " + ", ".join(f"F{cmd & 0xf:X}={count}" for cmd, count in kinds.items()))
    print(f"final data: {frames[-2][3]} bytes; last F3 frame: {frames[-3][2]}")
    print(f"predicted boot-record CRC16: 0x{staged_image_crc16(image[:-16]):04x} "
          f"(first {len(image[:-16]) & 0xffff} staged bytes)")
    print("F5 is conditional on a successful F4 acknowledgement.")


if __name__ == "__main__":
    main()
