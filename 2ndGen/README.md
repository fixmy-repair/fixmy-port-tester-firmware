# Second-generation YCS Tail Plug

This directory is a separate reverse-engineering and firmware target for the
second-generation YCS tester. The first-generation firmware and its flash
layout do not apply to this unit.

## Supplied references

The vendor BIN, updater program, extracted UI assets, glyph tables,
instructions, and decompiled stock pseudocode stay local and are ignored by
Git. They can be
placed at the paths below for reproducible analysis; the repository contains
the reconstruction scripts and replacement source. The current display build
requires a local verified stock BIN to generate `firmware/stock_fonts.inc`
with `firmware/extract_fonts.py`.

- `升级固件/USBFIX_V0.4.6.bin`: 66,420-byte stock updater image, SHA-256
  `ea1465b623be5e1831f4957b96b317403850b6a27d6f250d7e91c597137e64e7`.
- `尾插板串口升级工具.exe`, `config.json`, `ui/`: supplied Windows serial updater.
- `hardware/stock-type-c-result.jpg`: photo of the connected second-generation
  tester's Type C Result screen. It displays individual pin measurements.
- `操作方法.png`: supplied updater instructions.

## Established firmware layout

The stock BIN contains a 66,404-byte application payload followed by a
16-byte updater descriptor. The descriptor specifies type `21`, firmware
version `46`, hardware version `0`, payload size `66404`, CRC32
`0xC03A6963`, and byte checksum `0x0053F14A`. Both checksums match the payload.

The application vector table is at the start of the payload. Its stack pointer
is `0x2001C3F0`, and its reset vector is `0x00005295`. The bytes at payload
offset `0x294` decode as startup code at absolute address `0x5294`, so the
application is linked for **flash base `0x5000`**. The address range below
`0x5000` is outside this updater image and must remain untouched by any
second-generation application flasher. The exact resident bootloader contents
and protections have not been read from hardware.

Decompiled stock command handling shows that `F0` update reset erases the
separate staging area `0x28000–0x4BFFF` (`0x24000` bytes). Image packets are
written there. `F5` resets the MCU; the boot process then handles the staged
image. The copy and recovery logic below `0x5000` is absent from the supplied
BIN and remains unverified. A replacement must retain this staging protocol.
The supplied Windows updater selects an external BIN. Its packaged archive
has no named firmware-image resource, and its OTA bytecode has no large literal
payload; see the [updater inventory](recovered/architecture.md). This does not
provide a bootloader backup or prove that an unnamed encoded resource is absent.

## Serial update protocol

The supplied updater uses CH340 serial at 1,000,000 baud, 8N1. Packets begin
with `0xA5`, followed by command, frame, one-byte payload length, payload, and
little-endian X25-style CRC16. The CRC also accumulates `0xFF - command`.
`protocol/ota_protocol.py` reconstructs the updater's image checks and packet
format. `protocol/package_image.py` builds that descriptor around an
application payload; a round-trip check reproduces the stock BIN byte for byte.
The packager limits application size to the address span `0x5000–0x27FFF`,
before the OTA staging region begins.
`protocol/ota_plan.py` reconstructs the stock updater's packet order as a dry
run, including 200-byte chunks and the final `F4` data packet. These scripts
do not flash the tester. The dry run also predicts the application's boot
record CRC16 using the stock routine's low-16-bit length behavior. The
composed updater runtime has also accepted the full standalone candidate in
Thumb emulation, crossing 8 KiB sector boundaries and leaving the mapped
boot region unchanged.
`protocol/flash_image.py` is a separate serial
flasher. It validates the image before opening a port, requires an explicit
`--flash` flag to transmit, checks each stock acknowledgement, and never sends
`F5` after a failed `F4` checksum response. It has been exercised only with a
fake serial link and, on 2026-12-14, transferred the first standalone
candidate to the second-generation tester. All 173 update frames were
acknowledged. `firmware/build_standalone.py` builds the still-unverified
replacement updater BIN in ignored `2ndGen/build/`. The user reported a black
screen after power-on and the serial updater did not answer; this is a failed
hardware boot check. Screen operation, scan behavior, and update recovery
remain unverified; see the
[hardware flash record](hardware/flash-validation.md).
The [read-first recovery plan](hardware/recovery-plan.md) notes that the
application starts halfway through an 8 KiB flash sector containing the end
of the bootloader, so direct SWD erase at `0x5000` requires special care. An
offline sector builder can preserve `0x4000–0x4FFF` from two matching full
SWD reads while substituting a validated application's first 4 KiB at
`0x5000–0x5FFF`; it never accesses the tester or supplies a programming
command.

On the connected second-generation unit at COM19, a communication-test packet
`A5 E1 00 00 D6 AD` received the same six-byte reply. The unit also
acknowledged the updater's reset (`F0`), handshake (`F1`), and reboot (`F5`)
commands. **The `F0` command erased the staging area**, an effect found after
the probe by decompiling its handler. No image metadata or data packets were
sent, and the application and boot region were not targeted. The standalone
protocol script no longer exposes `F0`. After the reboot acknowledgement, the unit powered off while COM19
remained present. Pressing its power button restored the normal screen and the
`E1` communication-test reply. This is stock updater behavior.

## Current status

Ghidra recovered 367 application functions as exploratory pseudocode in
`recovered/USBFIX_V0.4.6.decompiled.c`. The stock scan selects 20 measurement
positions individually and collects five values per position. The recovered
[scan-to-display map](recovered/scan-map.md) identifies all 20 distinct Type-C
result slots. The [architecture map](recovered/architecture.md) records startup,
RAM, scheduler, scan, UI, and updater behavior. The stock image identifies its MCU library
as HC32F46x. The
physical USB-C-to-HDMI breakout map, complete hardware behavior, and display
paths still need reconstruction. The [firmware reconstruction](firmware/README.md)
contains stock-checked scan, GPIO, ADC, timer, keys, battery levels,
test-start sound,
Type-C and Lightning result pages, a local result summary, LCD drawing, and application-side update
modules. Its
`gen2_app.c` links those into a standalone **unverified candidate** and
`build_standalone.py` packages an updater BIN below the `0x28000` staging
boundary. A linked-image emulator check reaches the idle loop, completes a
simulated Type-C test, switches and retests the HDMI page, and echoes a serial
ping. It also checks the Type-C, HDMI, raw HDMI, summary, and return-to-result
navigation cycle. The serial updater also answers a ping when LCD setup is forced to
fail in emulation. The LCD pixel stream is stubbed in this integration check. The candidate has
been transferred but has not been verified booting or scanning on hardware. A
separate stock-based HDMI scan diagnostic also builds offline. Neither is a
release-ready second-generation replacement. No first-generation image
should be flashed onto this unit.

The recovered HC32 EFM register sequence now has a bounded flash driver in
`firmware/ota_efm_hc32.c`. It restricts operations to the updater staging
area and boot record, with status checks, readback, and interrupt-state
preservation. Its target code passes offline EFM-bus emulation, but it is not
yet integrated into a complete replacement or exercised on hardware.
The updater runtime in `firmware/ota_runtime.c` now combines packet receipt,
staging, verification, boot-record commit, and ACK generation. A complete
small-image transfer and the full stock image pass offline Thumb emulation.
`firmware/usart3_link.c`
handles receive and ACK/reset ordering, and `firmware/usart3_startup.c` sets
up the stock USART3 pins and registers. The [clock trace](recovered/clock-map.md)
derives an expected 168 MHz core clock and 84 MHz PCLK1 from the stock image.
These modules link into the standalone candidate but still need hardware
validation. They do not prove bootloader acceptance.

The portable [updater model](firmware/README.md) now reproduces the stock
UART packet framing and command filter, packet and staged-image CRCs, and
builds the eight-byte boot record after an explicit staged-size and
byte-checksum check. The separate modules above supply the flash and UART
pieces; the bootloader remains unread and the first custom Gen 2 image has
been transferred, with on-device boot and recovery verification pending.
The update-session source also runs the stock packet sequence as offline
command decisions and checks immediate replies against the stock dispatcher.
An [offline flash-plan emulator](firmware/README.md) now carries the supplied
stock image through staging and boot-record preparation while checking every
requested address. Its hardware drivers still need physical testing and a
verified boot handoff.

The [HDMI pin worksheet](hardware/hdmi-pin-map.md) records the user's updated
second-generation contact checks with the breakout logo facing the display.
It maps HDMI pins 1–8, 11–19 to reported USB-C contacts and stock scan
positions. Pins 9 and 10, electrical independence, and the reverse plug
orientation still need direct measurement.

## Friend beta bundle

`py -3.13 2ndGen/package_beta.py` builds the latest standalone Gen2 updater
image and a Windows GUI flasher, then writes
`2ndGen/build/FixMY-Gen2-Beta-v0.4.7.zip`. The archive contains the EXE,
exact BIN, SHA-256 manifest, and [test instructions](FRIEND-BETA-README.txt).
Building requires the local verified stock BIN and extracted font include,
GNU Arm tools, PyInstaller, and pyserial. The packaging script runs the EXE's
offline image self-check before creating the ZIP. The flasher sends no update
commands until the operator selects Flash; it checks the `E1` response before
the first erase command and checks each update acknowledgement.

**Hardware status:** the earlier standalone candidate caused a black screen
on the only tested Gen2 unit. The current image includes offline startup and
UART corrections but has not booted on hardware. This bundle is for an
informed spare-device test, not a verified release. A failed boot may require
SWD recovery. The resident bootloader has not been dumped.

## Layout

- `hardware/`: photos and measured second-generation board behavior.
- `protocol/`: serial packet and image-format reconstruction.
- `firmware/`: offline second-generation diagnostic extension and checks.
- `recovered/`: static analysis scripts and extracted updater bytecode.
- `build/`: ignored analysis output and temporary tools.

Static checks:

```powershell
py -3.13 2ndGen\protocol\ota_protocol.py
py -3.13 2ndGen\protocol\test_ota_protocol.py
py -3.13 2ndGen\protocol\test_flash_image.py
py -3.13 2ndGen\recovered\inspect_firmware.py
py -3.13 2ndGen\recovered\inspect_scheduler.py
```
