"""Query the connected device's information record; no firmware writes.

Usage: python -m protocol.query_info COM18
The request matches mAi.exe 0x4A2360 and firmware 0x1248C.
"""

import argparse
import time

import serial

from .frame import Frame, HOST_MARKER, decode_exact


def query_info(port: str, baudrate: int = 115200) -> Frame:
    request = Frame(HOST_MARKER, 1, 4, 0, 0, b"\x00").encode()
    with serial.Serial(port, baudrate=baudrate, timeout=0.25, write_timeout=3) as device:
        device.reset_input_buffer()
        device.write(request)
        deadline = time.monotonic() + 5
        diagnostics = bytearray()
        while time.monotonic() < deadline:
            first = device.read(1)
            if not first:
                continue
            if first[0] != HOST_MARKER:
                diagnostics.extend(first)
                continue
            header = first + device.read(7)
            if len(header) != 8:
                break
            length = header[1] | header[2] << 8
            if not 1 <= length <= 1024:
                diagnostics.extend(header)
                continue
            payload = device.read(length)
            if len(payload) != length:
                break
            try:
                response = decode_exact(header + payload)
            except ValueError:
                diagnostics.extend(header + payload)
                continue
            if (response.model, response.command) == (1, 4):
                return response
        raise TimeoutError(f"No information frame; diagnostic prefix={diagnostics[:128]!r}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("port")
    parser.add_argument("--baudrate", type=int, default=115200)
    arguments = parser.parse_args()
    result = query_info(arguments.port, arguments.baudrate)
    print(f"model={result.model} command={result.command} arg0={result.arg0} arg1={result.arg1}")
    print(f"payload={result.payload.hex()}")
    print(f"ascii={result.payload.decode('ascii', errors='replace')!r}")
