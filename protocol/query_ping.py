"""Check the connected Tail Plug's non-flash model-1 ping reply.

Usage: python -m protocol.query_ping COM18
The application returns ``OY``; the live bootloader returns ``UY``.
"""

import argparse
import time

import serial

from .frame import Frame, HOST_MARKER, decode_exact


def query_ping(port: str, baudrate: int = 115200) -> Frame:
    request = Frame(HOST_MARKER, 1, 1, 0, 0, b"\x00").encode()
    with serial.Serial(port, baudrate=baudrate, timeout=0.25,
                       write_timeout=3) as device:
        device.reset_input_buffer()
        device.write(request)
        deadline = time.monotonic() + 5
        buffer = bytearray()
        while time.monotonic() < deadline:
            buffer.extend(device.read(64))
            while buffer:
                marker = buffer.find(bytes((HOST_MARKER,)))
                if marker < 0:
                    buffer.clear()
                    break
                del buffer[:marker]
                if len(buffer) < 8:
                    break
                length = buffer[1] | buffer[2] << 8
                if not 1 <= length <= 0x500:
                    del buffer[0]
                    continue
                if len(buffer) < length + 8:
                    break
                packet = bytes(buffer[:length + 8])
                del buffer[:length + 8]
                try:
                    response = decode_exact(packet)
                except ValueError:
                    continue
                if (response.model, response.command) == (1, 1):
                    if response.payload not in (b"OY", b"UY"):
                        raise ValueError(f"Unexpected ping payload {response.payload!r}")
                    return response
        raise TimeoutError("No valid Tail Plug ping reply")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("port")
    parser.add_argument("--baudrate", type=int, default=115200)
    args = parser.parse_args()
    result = query_ping(args.port, args.baudrate)
    print(f"Ping passed on {args.port}: {result.payload.decode('ascii')}")
