# Observed Tail Plug board

See [memorymap.md](memorymap.md) for flash, SRAM, vectors, and bootloader
boundaries recovered from the image and the HDSC device pack.
See [usb-reconstruction.md](usb-reconstruction.md) for the CDC path and
[debug-and-recovery.md](debug-and-recovery.md) for the planned flash backup.
See [power-monitor.md](power-monitor.md) for the I²C measurement path.
See [preferences.md](preferences.md) for the recovered read-only settings log.

The user supplied [front](front.png) and [back](back.png) photographs of the
connected board. The main MCU marking in the front photo reads **HDSC
HC32F460KETA**. The back silkscreen reads `自动尾插检测仪 V1.0` and `2024.8.29`.
The four upper-edge test pads appear labeled `GND`, `CLK`, `DIO`, and `3.3V`.
The intermediate pads have not been electrically verified as SWCLK and SWDIO.

Windows reported the connected unit as a USB composite device with
`VID_2E88`, `PID_4603`, serial `00000000050C`, and CDC serial port `COM18`
on 2026-12-10. The COM number is assigned by Windows and may change.

The [HDSC device pack](https://github.com/hdscmcu/pack/blob/master/HDSC.HC32F460.pdsc)
declares `HC32F460KETA` with 512 KiB flash at `0x00000000` and 188 KiB
primary RAM at `0x1FFF8000` plus 4 KiB retention RAM at `0x200F0000`.
The recovered application image starts at `0xE000`, leaving the preceding
56 KiB outside the supplied `.bin`. The application has a routine at
`0x143A4` that reads the vector table at address zero and jumps through its
reset entry, consistent with a separate bootloader there. That region has
not been read from this device.

The application and matched HDSC driver source establish a preliminary
[MCU pin map](pinmap.md), including the three buttons and display SPI pins.

## Device test status

- USB enumeration: observed.
- Read-only information query over `COM18`: succeeded on 2026-12-10. The
  device returned `YCS`, `Tail`, `Y10.0`, and version `0101043`, which matches
  the photographed About screen. The firmware emits plain-text diagnostics
  before the binary response, so the query reader skips to the frame marker.
- A second read-only identity query on 2026-12-11 passed the USB smoke check.
  Its chip-ID hash and version baseline is stored in ignored local file
  `backups/live-identity-baseline.json` for comparison after a trial boot.
- Vendor firmware update log: historical successful transfers, not a test on
  this attached unit.
- Readback of flash: not yet performed.
- Recreated firmware installed or tested: not yet performed.
