"""Windows GUI for the experimental FixMY Port Tester firmware updater."""

from __future__ import annotations

import hashlib
import queue
import sys
import threading
import tkinter as tk
from pathlib import Path
from tkinter import filedialog, messagebox, simpledialog, ttk

from serial.tools import list_ports

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from protocol.flash_direct import VID_PID, flash, validate_image  # noqa: E402


BETA_FILENAME = "next-trial-unverified.bin"
BETA_SHA256 = "971155af7a87d7ad55f7e3b0aefb2dd5ea06b1bab8f85d244fc07a039d8cf3c7"


def bundled_image_path() -> Path:
    if hasattr(sys, "_MEIPASS"):
        return Path(sys._MEIPASS) / BETA_FILENAME
    return ROOT / "artifacts" / BETA_FILENAME


def load_image(path: Path) -> tuple[bytes, str]:
    image = path.read_bytes()
    validate_image(image)
    digest = hashlib.sha256(image).hexdigest()
    if path.resolve() == bundled_image_path().resolve() and digest != BETA_SHA256:
        raise ValueError("The bundled beta firmware failed its SHA256 check")
    return image, digest


def tester_ports() -> list[str]:
    return sorted(
        port.device for port in list_ports.comports()
        if (port.vid, port.pid) == VID_PID
    )


class FlasherWindow(tk.Tk):
    def __init__(self) -> None:
        super().__init__()
        self.title("FixMY Port Tester Flasher — Beta")
        self.geometry("680x510")
        self.minsize(580, 450)
        self.events: queue.Queue[tuple[str, str]] = queue.Queue()
        self.port = tk.StringVar()
        self.image_path = tk.StringVar(value=str(bundled_image_path()))
        self.status = tk.StringVar(value="Select the tester's USB serial port and verify the image.")
        self._build_ui()
        self.refresh_ports()
        self.after(100, self._drain_events)

    def _build_ui(self) -> None:
        body = ttk.Frame(self, padding=16)
        body.pack(fill="both", expand=True)
        ttk.Label(body, text="FixMY Port Tester Flasher", font=("Segoe UI", 17, "bold")).pack(anchor="w")
        warning = (
            "BETA — experimental application firmware. The bootloader is not included or backed up. "
            "A failed flash may require SWD recovery. Use only with a compatible HC32F460 Tail tester "
            "and a verified recovery plan. Never disconnect power while writing."
        )
        ttk.Label(body, text=warning, foreground="#a02020", wraplength=640).pack(anchor="w", pady=(8, 14))

        port_row = ttk.Frame(body)
        port_row.pack(fill="x", pady=3)
        ttk.Label(port_row, text="Tester port", width=13).pack(side="left")
        self.port_box = ttk.Combobox(port_row, textvariable=self.port, state="readonly", width=16)
        self.port_box.pack(side="left", fill="x", expand=True)
        ttk.Button(port_row, text="Refresh", command=self.refresh_ports).pack(side="left", padx=(8, 0))

        image_row = ttk.Frame(body)
        image_row.pack(fill="x", pady=3)
        ttk.Label(image_row, text="Firmware BIN", width=13).pack(side="left")
        ttk.Entry(image_row, textvariable=self.image_path, state="readonly").pack(side="left", fill="x", expand=True)
        ttk.Button(image_row, text="Browse…", command=self.choose_image).pack(side="left", padx=(8, 0))

        actions = ttk.Frame(body)
        actions.pack(fill="x", pady=(12, 8))
        ttk.Button(actions, text="Verify image", command=self.verify_image).pack(side="left")
        self.flash_button = ttk.Button(actions, text="Flash selected tester…", command=self.start_flash)
        self.flash_button.pack(side="right")
        ttk.Label(body, textvariable=self.status, wraplength=640).pack(anchor="w", pady=(0, 8))

        ttk.Label(body, text="Activity log").pack(anchor="w")
        self.log = tk.Text(body, height=12, state="disabled", wrap="word")
        self.log.pack(fill="both", expand=True)
        self._append("Bundled beta image: " + str(bundled_image_path()))

    def _append(self, message: str) -> None:
        self.log.configure(state="normal")
        self.log.insert("end", message + "\n")
        self.log.see("end")
        self.log.configure(state="disabled")

    def refresh_ports(self) -> None:
        ports = tester_ports()
        self.port_box.configure(values=ports)
        if self.port.get() not in ports:
            self.port.set(ports[0] if len(ports) == 1 else "")
        self.status.set(
            f"Found {len(ports)} compatible USB serial port(s)."
            if ports else "No 2E88:4603 Tail tester found. Connect it and click Refresh."
        )

    def choose_image(self) -> None:
        choice = filedialog.askopenfilename(
            title="Select application firmware BIN",
            filetypes=[("Firmware BIN", "*.bin"), ("All files", "*.*")],
        )
        if choice:
            self.image_path.set(choice)
            self.verify_image()

    def verify_image(self) -> None:
        try:
            image, digest = load_image(Path(self.image_path.get()))
        except (OSError, ValueError) as error:
            self.status.set(f"Image rejected: {error}")
            messagebox.showerror("Image rejected", str(error), parent=self)
            return
        label = "bundled beta" if digest == BETA_SHA256 else "custom image"
        self.status.set(f"Valid {label}: {len(image):,} bytes; SHA256 {digest}")
        self._append(self.status.get())

    def start_flash(self) -> None:
        selected_port = self.port.get()
        if selected_port not in tester_ports():
            messagebox.showerror("Tester not found", "Refresh and select a connected Tail tester.", parent=self)
            return
        try:
            image, digest = load_image(Path(self.image_path.get()))
        except (OSError, ValueError) as error:
            messagebox.showerror("Image rejected", str(error), parent=self)
            return
        prompt = (
            f"Flash {len(image):,} bytes to {selected_port}?\n\n"
            f"SHA256: {digest}\n\n"
            "This is experimental firmware. The tool writes only after the device reports boot/update "
            "mode, but it cannot make a flash backup or guarantee recovery."
        )
        if not messagebox.askyesno("Confirm firmware flash", prompt, icon="warning", parent=self):
            return
        typed = simpledialog.askstring(
            "Final confirmation", "Type FLASH to begin writing:", parent=self
        )
        if typed != "FLASH":
            self._append("Flash cancelled before any firmware data was sent.")
            return
        self.flash_button.configure(state="disabled")
        self.status.set("Flashing — keep the tester connected.")
        self._append(f"Starting {selected_port}: {digest}")
        threading.Thread(target=self._flash_worker, args=(selected_port, image), daemon=True).start()

    def _flash_worker(self, port: str, image: bytes) -> None:
        try:
            flash(port, image, progress=lambda line: self.events.put(("log", line)))
        except Exception as error:
            self.events.put(("error", f"{type(error).__name__}: {error}"))
        else:
            self.events.put(("done", "All blocks acknowledged. Check the tester display and USB identity."))

    def _drain_events(self) -> None:
        try:
            while True:
                kind, message = self.events.get_nowait()
                self._append(message)
                if kind in {"done", "error"}:
                    self.flash_button.configure(state="normal")
                    self.status.set(message)
                    if kind == "error":
                        messagebox.showerror("Flash stopped", message, parent=self)
                    else:
                        messagebox.showinfo("Transfer complete", message, parent=self)
        except queue.Empty:
            pass
        self.after(100, self._drain_events)


def main() -> None:
    if "--self-test" in sys.argv:
        image, digest = load_image(bundled_image_path())
        if digest != BETA_SHA256 or len(image) != 187380:
            raise SystemExit("Bundled firmware does not match the beta release")
        return
    FlasherWindow().mainloop()


if __name__ == "__main__":
    main()
