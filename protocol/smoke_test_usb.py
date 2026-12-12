"""USB identity, non-flash ping, and optional monitor check for a trial boot.

Scans for VID 2E88 / PID 4603 unless --port is supplied. Commands sent are
model 1/4 (information), model 1/1 (RAM-only ping), and, when requested,
model 4/5 (temporary telemetry).
No update, boot-entry, or flash-write command is used.
"""

import argparse
import hashlib
import json
import math
from pathlib import Path
from statistics import median

from serial.tools import list_ports

from .capture_monitor import capture
from .query_info import query_info
from .query_ping import query_ping


VID = 0x2E88
PID = 0x4603


def choose_port(explicit: str | None) -> str:
    if explicit:
        return explicit
    matches = [port.device for port in list_ports.comports()
               if (port.vid, port.pid) == (VID, PID)]
    if len(matches) != 1:
        raise RuntimeError(f"Expected one Tail Plug CDC port, found {matches}")
    return matches[0]


def identify(payload: bytes) -> dict:
    brand = payload[:0x18].split(b"\0", 1)[0]
    if len(payload) != 92 or brand not in (b"YCS", b"Qianli") or \
       payload[0x18:0x1D] != b"Tail\0" or \
       payload[0x30:0x36] not in (b"Y10.0\0", b"Q10.0\0") or \
       payload[0x40:0x43] != b"24\0":
        raise ValueError("USB information record has unexpected fixed fields")
    version = payload[0x38:0x40].split(b"\0", 1)[0].decode("ascii")
    uid = payload[0x44:0x5C]
    if len(uid) != 24 or any(chr(value) not in "0123456789ABCDEF" for value in uid):
        raise ValueError("USB information record has an invalid chip identifier")
    return {
        "version": version,
        "uid_sha256": hashlib.sha256(uid).hexdigest(),
    }


def check_monitor_frames(frames, expected_voltage: float | None = None,
                         expected_current: float | None = None,
                         voltage_tolerance: float = 0.2,
                         current_tolerance: float = 0.03) -> tuple[int, float, float]:
    valid = [frame.payload for frame in frames if len(frame.payload) == 8]
    if not valid:
        raise ValueError("No valid Supply Monitor telemetry frames received")
    voltages = [int.from_bytes(payload[4:], "big") / 1000.0 for payload in valid]
    currents = [int.from_bytes(payload[:4], "big") / 10000.0 for payload in valid]
    voltage = median(voltages)
    current = median(currents)
    if expected_voltage is not None and abs(voltage - expected_voltage) > voltage_tolerance:
        raise ValueError(f"Monitor voltage {voltage:.3f} V differs from screen "
                         f"{expected_voltage:.3f} V")
    if expected_current is not None and abs(current - expected_current) > current_tolerance:
        raise ValueError(f"Monitor current {current:.4f} A differs from screen "
                         f"{expected_current:.4f} A")
    return len(valid), voltage, current


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--port", help="CDC port; auto-detected by VID/PID when omitted")
    parser.add_argument("--record-baseline", type=Path,
                        help="Create a JSON identity baseline; refuses overwrite")
    parser.add_argument("--baseline", type=Path,
                        help="Compare this boot with a saved identity baseline")
    parser.add_argument("--monitor-seconds", type=float, default=0.0,
                        help="Also require telemetry; leave Supply Monitor open")
    parser.add_argument("--expected-voltage", type=float,
                        help="Voltage shown on Supply Monitor during capture")
    parser.add_argument("--expected-current", type=float,
                        help="Current shown on Supply Monitor during capture")
    parser.add_argument("--voltage-tolerance", type=float, default=0.2)
    parser.add_argument("--current-tolerance", type=float, default=0.03)
    args = parser.parse_args()
    if args.record_baseline and args.baseline:
        parser.error("Choose either --record-baseline or --baseline")
    if not math.isfinite(args.monitor_seconds) or args.monitor_seconds < 0:
        parser.error("--monitor-seconds must be finite and nonnegative")
    if (args.expected_voltage is not None or args.expected_current is not None) and \
       args.monitor_seconds == 0:
        parser.error("Expected measurements require --monitor-seconds")
    for name in ("expected_voltage", "expected_current", "voltage_tolerance",
                 "current_tolerance"):
        value = getattr(args, name)
        if value is not None and (not math.isfinite(value) or value < 0):
            parser.error(f"--{name.replace('_', '-')} must be finite and nonnegative")
    try:
        port = choose_port(args.port)
        record = identify(query_info(port).payload)
        if args.baseline:
            expected = json.loads(args.baseline.read_text(encoding="utf-8"))
            if record != expected:
                raise ValueError("USB version or chip identifier differs from baseline")
        if query_ping(port).payload != b"OY":
            raise ValueError("Device is in boot/update mode, not running the application")
        if args.record_baseline:
            args.record_baseline.parent.mkdir(parents=True, exist_ok=True)
            with args.record_baseline.open("x", encoding="utf-8") as file:
                json.dump(record, file, indent=2)
                file.write("\n")
        print(f"USB identity and ping passed on {port}: version {record['version']}")

        if args.monitor_seconds:
            frames = capture(port, args.monitor_seconds)
            count, voltage, current = check_monitor_frames(
                frames, args.expected_voltage, args.expected_current,
                args.voltage_tolerance, args.current_tolerance)
            print(f"Monitor passed: {count} frames, median {voltage:.3f} V, {current:.4f} A")
    except (OSError, RuntimeError, ValueError, TimeoutError) as error:
        parser.exit(1, f"USB smoke test failed: {error}\n")


if __name__ == "__main__":
    main()
