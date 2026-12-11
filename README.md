# YCS Tail Plug Firmware Reconstruction

**FixMY Repairs** reverse engineering project for the YCS Tail Plug USB-C and
Lightning tester, with an experimental HDMI pin-diagnostic page for the
Mozzwald HDMI breakout adapter.

This repository contains the supplied `Tail-YCS.bin` application image, its
decompiled representation, and buildable modules reconstructed from it. The
original application source and the device's bootloader are not present.
The goal is to recreate a working replacement and test it on the connected
HC32F460KETA unit.

> [!IMPORTANT]
> The rebuilt firmware has **not been installed or validated on hardware**.
> [`prototype-unverified.bin`](artifacts/prototype-unverified.bin) is an offline
> build, not a verified update. The original bootloader is missing from the
> supplied image, and no full-flash backup exists for the test unit.

## Emulator screenshots

The renders below show the current reconstructed display. Example diode and
power values are simulated; they are not live measurements from the HDMI
adapter or a flashed prototype.

![Type-C, HDMI, Lightning, and Supply Monitor emulator pages](docs/screenshots/page-overview.png)

| HDMI pin page | Settings page |
| --- | --- |
| ![HDMI pin diagnostics](docs/screenshots/hdmi.png) | ![Settings menu](docs/screenshots/settings.png) |

Individual pages: [Type-C](docs/screenshots/type-c.png),
[HDMI](docs/screenshots/hdmi.png),
[Lightning](docs/screenshots/lightning.png),
and [Supply Monitor](docs/screenshots/supply-monitor.png).

## HDMI diagnostic page (offline prototype)

The offline prototype now includes an HDMI pin-diagnostic page using the
[Mozzwald HDMI breakout adapter](https://mozzwald.com/product/hdmi2usbc-mechanic-t-824/).
This adapter maps a male HDMI connector to a female USB-C connector for
diode-style pin checks; it is not a video converter. The user reports that the
adapter works with their original YCS tester. The new page labels all 19 HDMI
pins and displays the reconstructed Type-C scan values without making a
pass/fail judgment. Four pins share one scan value; this limitation is
documented in the hardware notes. The contact map, electrical stimulus, and
physical behavior still need validation before this replacement firmware can
be used on the device.
See [HDMI diagnostic evidence and limits](hardware/hdmi-breakout.md).

## Current results

- [Recovered pseudocode and function map](recovered/README.md): 565 decompiled
  functions, two assembly fallbacks, and a separately traced timer callback; 81 HDSC 3.2.0 driver names matched to
  the original source. The compressed startup data has also been expanded to
  recover the original 34-state event and draw tables.
- [Buildable C modules](firmware/README.md): serial framing and parsing,
  identity reply, USB CDC transport, clock, buttons, display, SPI3 and I2C3
  setup, ADC inputs, an INA226-compatible power monitor, signal selectors,
  on-chip temperature sensing, original bitmap fonts, menu icons, the
  photographed Settings hierarchy and original About artwork, static Type-C and Lightning diagrams,
  reconstructed connector classification, ADC scan sequences, and connector
  result overlays, a read-only original preference log parser, and HDSC
  driver source. Two offline-only images link at `0xE000`: an integration
  prototype with Type-C, HDMI pin view, Lightning, Supply Monitor, RAM-only Settings
  navigation, USB telemetry, an auto shutdown timer, a button tone, and
  low-battery warning and shutdown paths, plus a USB information probe.
  The offline linker checks that no loadable image bytes enter the missing
  bootloader region below `0xE000`.
  Neither is a usable replacement yet.
- [Host protocol](protocol/README.md): information query, update block frames,
  and offline boot entry packet construction. The information query was
  checked against the connected unit. Loaded Supply Monitor frames matched
  the displayed voltage and current. No boot entry or flash write was sent.
- [Board evidence](hardware/README.md): front/back photographs, screen photos,
  recovered pins, [memory map](hardware/memorymap.md),
  [USB reconstruction](hardware/usb-reconstruction.md),
  [power-monitor evidence](hardware/power-monitor.md), and
  [connector result evidence](hardware/connector-results.md),
  [shutdown timer and power control](hardware/shutdown-timer.md),
  [debug and recovery plan](hardware/debug-and-recovery.md). The
  [backup verifier](hardware/verify_flash_backup.py) checks two full raw SWD
  readbacks or complete manufacturer ISP HEX uploads, the bootloader vectors,
  and an exact application match before any flash test. The guarded SWD restore
  path also restores changed preference sectors from those verified backups
  before restoring the application.
- [Baseline](baseline/README.md): an exact-byte control build that embeds the
  original binary. It is not a source reconstruction.

## Verify the current work

From a PowerShell prompt in this directory:

```powershell
./firmware/build.ps1
./firmware/link_prototype.ps1
./firmware/link_prototype.ps1 -UsbProbe
python firmware/test_menu_navigation.py
python firmware/test_hdmi_mapping.py
python recovered/compare_menu_events.py
python recovered/compare_prefs_version.py
python recovered/compare_channel_select.py
python recovered/compare_connector_detect.py
python recovered/compare_usb_identity.py
python recovered/compare_splash_layout.py
python recovered/compare_usb_bsp.py
python recovered/compare_timer_irq.py
python firmware/test_usb_receive.py
python firmware/test_usb_transmit.py
python firmware/test_connector_init.py
python firmware/test_startup_emulated.py
python firmware/test_verify_image_branches.py
python firmware/test_app_loop_order.py
python firmware/test_app_connector_loop.py
python firmware/test_update_protocol.py
python firmware/test_prefs_version_plan.py
python recovered/compare_update_dispatch.py
python firmware/test_battery_safety.py
python firmware/test_monitor_mode.py
python firmware/render_settings_emulated.py main
python firmware/render_settings_emulated.py hdmi
python firmware/render_settings_emulated.py all
python -m unittest protocol.test_frame -q
python -m unittest protocol.test_smoke_test_usb -q
python firmware/verify_menu_glyphs.py
python recovered/verify_lcd_sequence.py
python recovered/decompress_init.py
python recovered/verify_pin_labels.py
python -m unittest discover -s hardware -p 'test*.py'
```

Once two complete flash backups pass the backup verifier, inspect the live
preference records without writing to the device:

```powershell
python hardware/inspect_preferences.py backups/flash-read-1.bin
```

The replacement still needs external connector pin routing, peripheral
validation, and a live check of the prepared SWD backup and restore path before
an installation test is possible. A compatible SWD adapter is not yet available
for a full flash backup of the connected unit. The manufacturer also documents
UART ISP readback, which needs an external 3.3 V USB-to-TTL adapter and verified
access to the programming and mode pins. Neither readback route has been tested
on this board.
