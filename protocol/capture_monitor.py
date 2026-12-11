"""Temporarily enable live monitor frames over CDC; restore state on exit.

The application dispatcher at 0x1248C handles model 4, command 5 in RAM.
Its main loop emits model 4, command 5 samples only while the Supply Monitor
screen is active (0x17AFC). This does not enter update mode or write flash.
"""

import argparse
import time

import serial

from .frame import Frame, HOST_MARKER, decode_exact


def capture(port: str, duration: float = 6.0) -> list[Frame]:
    enable = Frame(HOST_MARKER, 4, 5, 0, 0, b"\x00").encode()
    disable = Frame(HOST_MARKER, 4, 5, 0, 0, b"\x01").encode()
    results: list[Frame] = []
    buffer = bytearray()
    with serial.Serial(port, baudrate=115200, timeout=0.2, write_timeout=3) as device:
        device.reset_input_buffer()
        try:
            device.write(enable)
            deadline = time.monotonic() + duration
            while time.monotonic() < deadline:
                buffer.extend(device.read(256))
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
                    packet = bytes(buffer[: length + 8])
                    del buffer[: length + 8]
                    try:
                        frame = decode_exact(packet)
                    except ValueError:
                        continue
                    if (frame.model, frame.command) == (4, 5):
                        results.append(frame)
        finally:
            device.write(disable)
    return results


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("port")
    parser.add_argument("--seconds", type=float, default=6.0)
    args = parser.parse_args()
    frames = capture(args.port, args.seconds)
    print(f"monitor_frames={len(frames)}")
    for frame in frames[:20]:
        if len(frame.payload) == 8:
            current_a = int.from_bytes(frame.payload[:4], "big") / 10000
            voltage_v = int.from_bytes(frame.payload[4:], "big") / 1000
            print(f"current_a={current_a:.4f} voltage_v={voltage_v:.3f} raw={frame.payload.hex()}")
        else:
            print(f"unexpected_payload={frame.payload.hex()}")
