"""Small Windows GUI for one validated FixMY second-generation beta image."""

from __future__ import annotations

import argparse
import hashlib
import json
import queue
import sys
import threading
import tkinter as tk
from pathlib import Path
from tkinter import messagebox, ttk

import serial
from serial.tools import list_ports

from flash_image import flash, send_checked
from ota_plan import packet_plan, validate_image
from ota_protocol import CMD_TEST, packet


IMAGE_NAME = "USBFIX-FixMY-gen2-v0.4.7-unverified.bin"
MANIFEST_NAME = "image-manifest.json"


def bundle_dir() -> Path:
    return Path(sys.executable if getattr(sys, "frozen", False) else __file__).resolve().parent


def load_bundle(directory: Path) -> tuple[bytes, dict]:
    manifest = json.loads((directory / MANIFEST_NAME).read_text(encoding="utf-8"))
    if manifest.get("device") != "YCS second-generation tail tester":
        raise ValueError("manifest is for a different tester")
    if manifest.get("image_file") != IMAGE_NAME:
        raise ValueError("manifest names an unexpected image")
    image = (directory / IMAGE_NAME).read_bytes()
    if len(image) != manifest.get("image_bytes"):
        raise ValueError("image size does not match the manifest")
    digest = hashlib.sha256(image).hexdigest()
    if digest != manifest.get("image_sha256"):
        raise ValueError("image SHA-256 does not match the manifest")
    validate_image(image)
    packet_plan(image)
    return image, manifest


class Flasher(tk.Tk):
    def __init__(self) -> None:
        super().__init__()
        self.title("FixMY Gen2 Beta Flasher")
        self.resizable(False, False)
        self.events: queue.Queue[tuple[str, object]] = queue.Queue()
        self.busy = False
        self.port = tk.StringVar()
        self.status = tk.StringVar(value="Checking image...")
        self.progress = tk.IntVar()
        self.image: bytes | None = None
        self.manifest: dict | None = None

        frame = ttk.Frame(self, padding=18)
        frame.grid(sticky="nsew")
        ttk.Label(frame, text="FixMY Gen2 beta", font=("Segoe UI", 15, "bold")).grid(
            row=0, column=0, columnspan=3, sticky="w")
        ttk.Label(frame, text="YCS second-generation tester only. Unverified on hardware.",
                  foreground="#9b2800").grid(row=1, column=0, columnspan=3, sticky="w", pady=(2, 12))
        ttk.Label(frame, text="Serial port").grid(row=2, column=0, sticky="w")
        self.ports = ttk.Combobox(frame, textvariable=self.port, width=24)
        self.ports.grid(row=2, column=1, sticky="ew", padx=(8, 8))
        self.refresh_button = ttk.Button(frame, text="Refresh", command=self.refresh_ports)
        self.refresh_button.grid(row=2, column=2)
        self.test_button = ttk.Button(frame, text="Test connection", command=self.test_connection)
        self.test_button.grid(row=3, column=0, columnspan=2, sticky="ew", pady=(14, 6))
        self.flash_button = ttk.Button(frame, text="Flash beta image", command=self.flash_image)
        self.flash_button.grid(row=3, column=2, sticky="ew", pady=(14, 6))
        ttk.Progressbar(frame, maximum=1000, variable=self.progress, length=400).grid(
            row=4, column=0, columnspan=3, sticky="ew")
        ttk.Label(frame, textvariable=self.status, wraplength=410).grid(
            row=5, column=0, columnspan=3, sticky="w", pady=(8, 8))
        self.log = tk.Text(frame, width=62, height=9, state="disabled", wrap="word")
        self.log.grid(row=6, column=0, columnspan=3)
        frame.columnconfigure(1, weight=1)
        self.refresh_ports()
        try:
            self.image, self.manifest = load_bundle(bundle_dir())
            self.status.set("Image verified. Select the tester COM port.")
            self.append_log(f"Image SHA-256: {self.manifest['image_sha256']}")
            self.append_log(f"Image: {len(self.image)} bytes; app base 0x5000")
        except (OSError, ValueError, KeyError, json.JSONDecodeError) as error:
            self.status.set("Image validation failed. Flashing is disabled.")
            self.append_log(str(error))
        self.after(100, self.drain_events)
        self.update_controls()

    def append_log(self, line: str) -> None:
        self.log.configure(state="normal")
        self.log.insert("end", line + "\n")
        self.log.see("end")
        self.log.configure(state="disabled")

    def refresh_ports(self) -> None:
        devices = [item.device for item in list_ports.comports()]
        self.ports["values"] = devices
        if self.port.get() not in devices and devices:
            self.port.set(devices[0])

    def update_controls(self) -> None:
        available = not self.busy
        self.refresh_button.configure(state="normal" if available else "disabled")
        self.test_button.configure(state="normal" if available else "disabled")
        self.flash_button.configure(
            state="normal" if available and self.image is not None else "disabled")

    def start_worker(self, action: str) -> None:
        port = self.port.get().strip()
        if not port:
            messagebox.showerror("Missing port", "Select or enter the tester COM port.")
            return
        self.busy = True
        self.progress.set(0)
        self.status.set(f"{action} on {port}...")
        self.append_log(f"{action}: {port}")
        self.update_controls()
        threading.Thread(target=self.worker, args=(action, port), daemon=True).start()

    def test_connection(self) -> None:
        self.start_worker("Testing connection")

    def flash_image(self) -> None:
        if self.image is None:
            return
        if not messagebox.askyesno(
            "Unverified Gen2 beta",
            "This image has not booted on a physical second-generation tester. "
            "An earlier candidate left the only tested unit with a black screen. "
            "Recovery may require SWD. Flash this spare tester?",
        ):
            return
        self.start_worker("Flashing")

    def worker(self, action: str, port: str) -> None:
        try:
            with serial.Serial(port, baudrate=1_000_000, timeout=0.2,
                               write_timeout=3.0) as link:
                link.reset_input_buffer()
                if action == "Testing connection":
                    send_checked(link, packet(CMD_TEST), 3.0)
                    self.events.put(("done", "E1 acknowledged. Gen2 identity must be checked on the case."))
                else:
                    assert self.image is not None
                    flash(link, self.image, lambda current, total:
                          self.events.put(("progress", (current, total))))
                    self.events.put(("done", "F5 acknowledged. Check the tester screen and retest on hardware."))
        except (OSError, TimeoutError, RuntimeError, ValueError) as error:
            self.events.put(("error", str(error)))

    def drain_events(self) -> None:
        while not self.events.empty():
            kind, value = self.events.get_nowait()
            if kind == "progress":
                current, total = value
                self.progress.set(current * 1000 // total)
                if current in (1, 2, 3, total - 1, total) or current % 32 == 0:
                    self.status.set(f"Acknowledged {current}/{total} packets")
            else:
                self.busy = False
                self.update_controls()
                self.status.set(str(value))
                self.append_log(str(value))
                if kind == "error":
                    messagebox.showerror("Update stopped", str(value))
        self.after(100, self.drain_events)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--self-test-file", type=Path,
                        help="write an offline bundle check to this JSON file and exit")
    args = parser.parse_args()
    if args.self_test_file:
        try:
            image, manifest = load_bundle(bundle_dir())
            report = {"ok": True, "image_bytes": len(image),
                      "image_sha256": manifest["image_sha256"],
                      "packet_count": len(packet_plan(image))}
        except (OSError, ValueError, KeyError, json.JSONDecodeError) as error:
            report = {"ok": False, "error": str(error)}
        args.self_test_file.write_text(json.dumps(report, indent=2), encoding="utf-8")
        return 0 if report["ok"] else 1
    Flasher().mainloop()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
