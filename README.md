# FixMY Port Tester Firmware

**FixMY Repairs** custom firmware project for the YCS TNS360 Tail Plug and
Qianli iBridge A3 port-tester family. It reconstructs the original USB-C and
Lightning diagnostics and adds an experimental HDMI pin-diagnostic page for
the Mozzwald HDMI breakout adapter. The replacement application has been
flashed and given a basic UI and USB check on one HC32F460-based unit; full
compatibility across both branded testers and measurement accuracy remain
unverified.

This repository contains the supplied `Tail-YCS.bin` application image, its
decompiled representation, and buildable modules reconstructed from it. The
original application source and the device's bootloader are not present.
The goal is to recreate a working replacement and test it on an HC32F460KETA
unit.

> [!IMPORTANT]
> [`prototype-unverified.bin`](artifacts/prototype-unverified.bin) was installed
> on one test unit on 2026-12-11. The bootloader acknowledged all 179 blocks,
> and the new application passed USB identity and ping checks. The user
> reports working Type-C, HDMI, and Lightning pages, rotary navigation,
> rotation, and connected test readouts on that unit. Measurement accuracy
> and HDMI pin mapping remain unverified.
> The bootloader is missing from the supplied image, and no full-flash backup
> exists for the test unit. The installed build has no USB update re-entry path.
> The current source now includes one, but it has only passed offline checks.
> See the [first device trial](hardware/trial-2026-12-11.md).

The [next unverified build](artifacts/next-trial-unverified.bin) includes USB
boot entry, a Settings update action with confirmation, single-contact
detection, press-to-retest, provisional HDMI colors, retained readings after
unplugging, faster scan timing, and an experimental USB Monitor page. It has
not been flashed to a device. The USB Monitor currently reports DC voltages
and an observed VBUS step; it does not decode USB or USB-PD data. See the
[USB communication feasibility notes](hardware/usb-monitor-feasibility.md)
for the separate hardware checks needed to send and receive data.

## Emulator screenshots

The renders below show the current reconstructed display. HDMI values were
transcribed from the user's paired screen photos; other example values are
simulated. These are offline renders, not live captures from the current build.

![Type-C, HDMI, Lightning, and Supply Monitor emulator pages](docs/screenshots/page-overview.png)

| HDMI pin page | Settings page |
| --- | --- |
| ![HDMI pin diagnostics](docs/screenshots/hdmi.png) | ![Settings menu](docs/screenshots/settings.png) |

The new [Update Mode settings row](docs/screenshots/settings-update.png) and
[confirmation screen](docs/screenshots/update-confirm.png) are emulator previews.

Individual pages: [Type-C](docs/screenshots/type-c.png),
[HDMI](docs/screenshots/hdmi.png),
[Lightning](docs/screenshots/lightning.png),
[Supply Monitor](docs/screenshots/supply-monitor.png), and
[USB Monitor](docs/screenshots/usb-monitor.png).

## HDMI diagnostic page (experimental prototype)

The prototype includes an HDMI pin-diagnostic page using the
[Mozzwald HDMI breakout adapter](https://mozzwald.com/product/hdmi2usbc-mechanic-t-824/).
This adapter maps a male HDMI connector to a female USB-C connector for
diode-style pin checks; it is not a video converter. The user reports that the
adapter works with their original YCS tester. The new page labels all 19 HDMI
pins and displays the reconstructed Type-C scan values without making a
pass/fail judgment. HDMI uses the recovered Type-C cutoffs: signal pins below
0.10 V show red `GND`, readings through 2.3 V show green numbers, `OL` from
above 2.3 V to below 10 V is yellow, and `OL` at 10 V or higher is red.
HDMI pin 17 is the expected ground pin: below 0.10 V is green there, and other
readings below 10 V are yellow. Four pins share one scan value; this limitation is
documented in the hardware notes. The contact map, electrical stimulus, and
physical behavior still need validation on the device.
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
  driver source. Two images link at `0xE000`: an integration
  prototype with Type-C, HDMI pin view, Lightning, Supply Monitor, RAM-only Settings
  navigation, USB telemetry, an auto shutdown timer, a button tone, and
  low-battery warning and shutdown paths, plus a USB information probe.
  The offline linker checks that no loadable image bytes enter the missing
  bootloader region below `0xE000`.
  The integration prototype has passed a USB startup check on one test unit;
  its other hardware functions remain unverified.
- [Host protocol](protocol/README.md): information query, boot-mode ping,
  and update block frames. The connected bootloader acknowledged the
  183,164-byte image and all 179 blocks. The replacement application then
  answered USB identity and ping with the original chip ID and version.
- [Board evidence](hardware/README.md): front/back photographs, screen photos,
  recovered pins, [memory map](hardware/memorymap.md),
  [USB reconstruction](hardware/usb-reconstruction.md),
  [power-monitor evidence](hardware/power-monitor.md), and
  [connector result evidence](hardware/connector-results.md),
  [shutdown timer and power control](hardware/shutdown-timer.md),
  [debug and recovery plan](hardware/debug-and-recovery.md). The
  [first direct USB trial](hardware/trial-2026-12-11.md) records the live
  boot-mode check, 179 acknowledgements, and postflash USB result. The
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
