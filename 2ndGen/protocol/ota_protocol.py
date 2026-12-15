"""Protocol reconstruction from the supplied second-generation updater.

Running this module without ``--ping`` only inspects the local stock image.
``--ping`` sends the communication-test command. Update commands are not
exposed: the stock F0 command erases its firmware staging region.
"""

from __future__ import annotations

import argparse
import hashlib
import struct
from pathlib import Path


START = 0xA5
CMD_TEST = 0xE1
CMD_UPDATE_RESET = 0xF0
CMD_UPDATE_HANDSHAKE = 0xF1
CMD_UPDATE_REBOOT = 0xF5
ACK_OK = 0x80
IMAGE_DESCRIPTOR = struct.Struct("<BBBBIII")
ROOT = Path(__file__).resolve().parents[1]
STOCK_IMAGE = ROOT / "升级固件" / "USBFIX_V0.4.6.bin"


def crc_accumulate(byte: int, crc: int) -> int:
    tmp = byte ^ (crc & 0xFF)
    tmp ^= (tmp << 4) & 0xFF
    return (crc >> 8) ^ (tmp << 8) ^ (tmp << 3) ^ ((tmp >> 4) & 0x0F)


def crc16(data: bytes, command: int) -> int:
    crc = 0xFFFF
    for byte in data:
        crc = crc_accumulate(byte, crc)
    return crc_accumulate(0xFF - command, crc)


def staged_image_crc16(payload: bytes) -> int:
    """CRC placed in the app's boot record after F4.

    Stock code loads the image length with LDRH, so the CRC covers only the
    low 16 bits of the payload length, then accumulates byte 0x7C. The record
    also carries the full 32-bit image length separately.
    """
    crc = 0xFFFF
    for byte in payload[:len(payload) & 0xFFFF]:
        crc = crc_accumulate(byte, crc)
    return crc_accumulate(0x7C, crc)


def image_crc32(data: bytes) -> int:
    """Updater CRC: each image byte is processed as a big-endian 32-bit word."""
    crc = 0xFFFFFFFF
    for byte in data:
        crc ^= byte
        for _ in range(4):
            for _ in range(8):
                crc = ((crc << 1) ^ (0x04C11DB7 if crc & 0x80000000 else 0)) & 0xFFFFFFFF
    return crc


def packet(command: int, frame: int = 0, data: bytes = b"") -> bytes:
    if len(data) > 255:
        raise ValueError("protocol length is one byte")
    body = bytes((START, command, frame, len(data))) + data
    return body + struct.pack("<H", crc16(body, command))


def parse_packets(stream: bytes) -> list[tuple[int, int, bytes]]:
    result = []
    cursor = 0
    while cursor + 6 <= len(stream):
        if stream[cursor] != START:
            cursor += 1
            continue
        data_length = stream[cursor + 3]
        end = cursor + 6 + data_length
        if end > len(stream):
            break
        chunk = stream[cursor:end]
        expected = crc16(chunk[:-2], chunk[1])
        actual = int.from_bytes(chunk[-2:], "little")
        if expected == actual:
            result.append((chunk[1], chunk[2], chunk[4:-2]))
            cursor = end
        else:
            cursor += 1
    return result


def inspect_image() -> None:
    image = STOCK_IMAGE.read_bytes()
    kind, firmware_version, hardware_version, reserved, size, crc32, checksum = (
        IMAGE_DESCRIPTOR.unpack(image[-16:])
    )
    payload = image[:-16]
    print(f"image: {STOCK_IMAGE.name}")
    print(f"size: {len(image)} bytes; payload: {len(payload)} bytes")
    print(f"SHA-256: {hashlib.sha256(image).hexdigest()}")
    print(
        f"descriptor: type={kind} firmware={firmware_version} "
        f"hardware={hardware_version} reserved={reserved} "
        f"size={size} crc32=0x{crc32:08x} checksum=0x{checksum:08x}"
    )
    print(f"size matches: {size == len(payload)}")
    print(f"checksum matches: {checksum == sum(payload) & 0xFFFFFFFF}")
    print(f"updater CRC32 matches: {crc32 == image_crc32(payload)}")
    print(f"test packet: {packet(CMD_TEST).hex(' ')}")


def ping(port: str) -> None:
    import serial

    command = packet(CMD_TEST)
    with serial.Serial(port, baudrate=1_000_000, timeout=0.8, write_timeout=1.0) as link:
        link.reset_input_buffer()
        link.write(command)
        reply = link.read(64)
    print(f"sent: {command.hex(' ')}")
    print(f"reply: {reply.hex(' ')}")
    print(f"decoded: {parse_packets(reply)}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--ping", metavar="PORT", help="send communication-test command")
    args = parser.parse_args()
    inspect_image()
    if args.ping:
        ping(args.ping)
