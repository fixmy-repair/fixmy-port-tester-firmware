# FixMY Port Tester Flasher (beta)

The Windows executable is a graphical wrapper around the reconstructed
[`protocol/flash_direct.py`](../protocol/flash_direct.py) updater. The release
build includes `next-trial-unverified.bin` inside the executable. It detects
USB serial ports with VID `2E88` / PID `4603`, checks the image vectors and
bundled SHA256, shows the selected port and image hash, and requires two
explicit confirmations before writing. It will send image blocks only after
the tester reports `UY` boot/update mode. If the application reports `OY`, it
requests boot mode and waits for `UY`; if that never appears, no image data is
sent. An acknowledged transfer is **not** a flash readback or proof of a
working application.

The bundled beta firmware has not been flashed or measured on hardware. The
original bootloader is absent from the supplied firmware and has not been
backed up. A failed update may require an SWD adapter and a verified full-flash
backup to recover. Do not use this beta on a unit you cannot afford to lose.

## Build on Windows

Install Python, `pyserial`, and `PyInstaller`, then run:

```powershell
./flasher/build_windows.ps1
```

The build script checks the firmware image, packages the executable, and
runs the executable's offline self-test. It does not connect to or flash a
tester. The resulting EXE is in `build/release/`.

## Use

1. Connect a compatible HC32F460-based Tail tester and select its USB serial
   port. Close other updater or serial-monitor software first.
2. Keep the included beta image selected, or choose a different validated
   application BIN. Review the displayed SHA256 and warning.
3. Click **Flash selected tester**, confirm the dialog, and type `FLASH`.
4. Keep the device connected until all blocks are acknowledged. Check its
   display and USB identity after restart.

The GUI cannot read or back up the bootloader. Its port, mode, vector, and
acknowledgement checks reduce accidental writes but do not guarantee recovery.
