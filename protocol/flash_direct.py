"""Direct YCS Tail firmware transfer over USB CDC, without mAi.exe.

This is an experimental live writer. It requires an exclusive COM port and
observes a USB disconnect/reconnect after the application boot-entry command
before it will send any firmware data. The bootloader is absent from the
supplied BIN, so its application write address cannot be independently read
back through this protocol.
"""

from __future__ import annotations

import argparse
import hashlib
import struct
import time
from pathlib import Path

import serial
from serial.tools import list_ports

from .frame import Frame, HOST_MARKER, decode_exact
from .query_info import query_info
from .transfer import BLOCK_SIZE, build_block_frame, build_enter_boot_frame, build_size_frame


VID_PID = (0x2E88, 0x4603)
APP_BASE = 0xE000
FLASH_END = 0x80000


def matching_ports() -> set[str]:
    return {
        item.device
        for item in list_ports.comports()
        if (item.vid, item.pid) == VID_PID
    }


def validate_image(image: bytes) -> None:
    if len(image) < 8 or len(image) > FLASH_END - APP_BASE:
        raise ValueError("image size is outside the application flash range")
    if (len(image) + BLOCK_SIZE - 1) // BLOCK_SIZE > 256:
        raise ValueError("image exceeds the one-byte block index")
    stack, reset = struct.unpack_from("<II", image)
    if not 0x1FFF0000 <= stack < 0x20000000:
        raise ValueError("first vector is not an SRAM stack pointer")
    if not APP_BASE <= (reset & ~1) < APP_BASE + len(image) or not reset & 1:
        raise ValueError("reset vector is outside the Thumb application image")


def read_frame(device: serial.Serial, seconds: float) -> Frame:
    deadline = time.monotonic() + seconds
    skipped = bytearray()

    def exact(count: int) -> bytes:
        data = bytearray()
        while len(data) < count and time.monotonic() < deadline:
            data.extend(device.read(count - len(data)))
        if len(data) != count:
            raise TimeoutError(f"short frame: {len(data)}/{count} bytes")
        return bytes(data)

    while time.monotonic() < deadline:
        first = device.read(1)
        if not first:
            continue
        if first[0] != HOST_MARKER:
            if len(skipped) < 128:
                skipped.extend(first)
            continue
        header = first + exact(7)
        length = header[1] | header[2] << 8
        if not 1 <= length <= 2048:
            raise ValueError(f"unexpected reply length {length}")
        return decode_exact(header + exact(length))
    raise TimeoutError(f"no response frame; diagnostic prefix={skipped!r}")


def expect_ack(device: serial.Serial, command: int, index: int, seconds: float) -> None:
    reply = read_frame(device, seconds)
    if (reply.model, reply.command, reply.arg0) != (4, command, index):
        raise ValueError(f"unexpected reply: {reply}")
    if reply.payload != b"Y":
        raise RuntimeError(f"device rejected command {command}, block {index}: {reply.payload!r}")


def wait_for_boot_port(old_port: str, seconds: float = 30.0) -> str:
    deadline = time.monotonic() + seconds
    saw_disconnect = False
    while time.monotonic() < deadline:
        ports = matching_ports()
        if old_port not in ports:
            saw_disconnect = True
        elif saw_disconnect:
            return old_port
        if saw_disconnect and ports:
            return sorted(ports)[0]
        time.sleep(0.02)
    raise TimeoutError("USB disconnect/reconnect was not observed; no firmware data was sent")


def flash(port: str, image: bytes) -> None:
    validate_image(image)
    identity = query_info(port)
    if b"Tail" not in identity.payload:
        raise ValueError("connected application did not identify as a Tail tester")
    print(f"Confirmed Tail application on {port}; sending boot entry", flush=True)

    with serial.Serial(port, 115200, timeout=0.05, write_timeout=3) as device:
        device.reset_input_buffer()
        device.write(build_enter_boot_frame().encode())
        device.flush()
    boot_port = wait_for_boot_port(port)
    print(f"Observed boot USB reconnect on {boot_port}", flush=True)

    # The application also accepts command 8 and command 3, but its command 3
    # addresses flash from zero. Reject an application still answering info.
    try:
        still_app = query_info(boot_port)
    except (TimeoutError, serial.SerialException):
        still_app = None
    if still_app is not None:
        raise RuntimeError("original application still responds after boot entry; no firmware data was sent")

    count = (len(image) + BLOCK_SIZE - 1) // BLOCK_SIZE
    with serial.Serial(boot_port, 115200, timeout=0.05, write_timeout=5) as device:
        device.reset_input_buffer()
        device.write(build_size_frame(image).encode())
        device.flush()
        expect_ack(device, 8, 0, 8)
        print(f"Bootloader accepted {len(image)} bytes; writing {count} blocks", flush=True)
        for index in range(count):
            device.write(build_block_frame(image, index).encode())
            device.flush()
            expect_ack(device, 3, index, 8)
            if (index + 1) % 8 == 0 or index + 1 == count:
                print(f"Acknowledged {index + 1}/{count} blocks", flush=True)


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("port", help="exclusive Tail USB CDC port, such as COM18")
    parser.add_argument("image", type=Path)
    parser.add_argument("--write", action="store_true", help="send boot and flash commands")
    args = parser.parse_args()
    image = args.image.read_bytes()
    validate_image(image)
    print(f"Image: {args.image.resolve()}")
    print(f"Size: {len(image)} bytes; SHA256: {hashlib.sha256(image).hexdigest()}")
    print(f"Blocks: {(len(image) + BLOCK_SIZE - 1) // BLOCK_SIZE}")
    if args.write:
        flash(args.port, image)
        print("All blocks acknowledged; check reboot and USB identity", flush=True)
    else:
        print("Dry run only; no serial port opened")


if __name__ == "__main__":
    main()
