# Recovery plan for the second-generation tester

The first standalone application transfer received all stock updater ACKs,
but the tester now has a black screen and does not answer the application-side
`E1` serial ping. COM19 is the CH340 USB-to-UART bridge and can remain visible
even when the MCU application is not running. No further `F0`–`F5` commands
should be sent unless a working updater endpoint is identified.
The vendor's supplied `../操作方法.png` explicitly says to perform the update
with the tester powered on, then power it on again after completion. It does
not describe a button combination or a separate recovery mode for a unit
whose application no longer starts.

## Conditional factory-ISP route

The stock application references HC32F46x libraries, but the tester's exact
MCU and board wiring have not been identified. For an **HC32F460**, the
[manufacturer's user manual](https://www.zlgmcu.com/data/upload/file/Utilitymcu/HC32F460-yhsc.pdf)
lists separate `PB11/MD` mode, `NRST`, `PA13/SWDIO`, and `PA14/SWCLK` pins.
A [ZLG technical FAQ](https://tech.zlgmcu.com/index.php?c=show&id=327&m=pdf&s=news)
reports that HC32F460 ISP entry requires a reset-pin level transition after
mode selection; a power cycle by itself did not enter ISP in their test.
The tester's power button has not been traced to `NRST` or `MD`, so holding it
while reconnecting USB is not evidence that factory ISP was requested.
The supplied Windows updater's inspected Python entry, UART, OTA, and config
modules use normal serial open/read/write calls and contain no DTR, RTS, or
break-control method reference; see
[`../recovered/inspect_updater_entry.py`](../recovered/inspect_updater_entry.py).
That observation provides no alternate software-only entry sequence for the
currently black-screen unit. It does not rule out an undocumented hardware
recovery route.

This is a possible recovery route **only after** the MCU marking and access to
`MD`, `NRST`, ground, power, and an ISP-supported UART are verified on this
specific board. Neither the CH340's COM19 enumeration nor a blank screen
establishes that the MCU is in ISP mode. Do not choose a factory ISP erase or
read-protection change before saving and checking the full flash, especially
the overlapping `0x4000–0x5FFF` boot/application sector described below.

## First SWD session: read only

1. Identify the actual MCU marking and SWD pads before attaching a probe.
   The supplied stock image uses HC32F46x libraries, but the case has not
   been opened and the exact part has not been confirmed.
2. Connect ground, SWDIO, SWCLK, and target voltage reference with target
   power supplied appropriately. Halt or connect under reset if needed.
3. Read the MCU identification, flash protection/option state, and a complete
   512 KiB main-flash image **before any erase or program operation**. Save
   two independent dumps and compare their hashes. Also save the first
   `0x5000` bytes separately as the resident boot region. Do not change read
   protection while trying to obtain a dump; on many MCUs that can erase flash.
4. Inspect the boot record at `0x7F000`, application vector at `0x5000`,
   staged image at `0x28000`, and whether the program counter reaches the
   application's reset handler. These observations distinguish failed OTA
   copying from an application startup fault.

The offline tool `../recovered/reproduce_failed_image.py` rebuilds the exact
image sent in the failed transfer and verifies its recorded SHA-256. After two
full dumps have been saved under ignored `2ndGen/build`, run:

```powershell
python 2ndGen/recovered/reproduce_failed_image.py
python 2ndGen/firmware/build_standalone.py
python 2ndGen/recovered/analyze_flash_dump.py 2ndGen/build/dump-a.bin 2ndGen/build/dump-b.bin --candidate-image 2ndGen/build/USBFIX-FixMY-gen2-v0.4.7-unverified.bin
```

The analyzer refuses truncated or differing dumps. It reports boot-region
hash, boot and application vector plausibility, boot-record fields and CRC,
and exact/prefix matches of stock, failed, and optionally corrected images
in the application and staging regions. The corrected BIN in the command
above is a local comparison reference only; it is not transmitted. The
analyzer does not write the tester or prepare an erase command. The
synthetic-dump checks are in `../recovered/test_analyze_flash_dump.py`.

The local HC32F460 EFM header defines flash sectors as `0x2000` (8 KiB).
Application base `0x5000` is **inside** the sector `0x4000–0x5FFF`. Thus a
sector erase intended for the first application bytes would also erase
bootloader bytes `0x4000–0x4FFF`. A blind SWD write of the stock application
at `0x5000` would violate the bootloader-preservation requirement. Recovery
must first establish whether the resident bootloader has its own entry path;
if programming that overlapping sector is unavoidable, a verified full-flash
backup and a carefully checked merged-sector restore are prerequisites.

`../recovered/prepare_merged_sector.py` can prepare that **first 8 KiB sector
as a local file only** after two complete, identical SWD reads exist. It
validates the candidate updater image, rejects erased or implausible boot
vectors, copies `0x4000–0x4FFF` byte for byte from the dump, and puts the
candidate's first 4 KiB at `0x5000–0x5FFF`. It does not generate later
application sectors, an erase plan, or any probe command. After examining
the two dumps and confirming the MCU and sector layout, its offline use is:

```powershell
python 2ndGen/recovered/prepare_merged_sector.py 2ndGen/build/dump-a.bin 2ndGen/build/dump-b.bin 2ndGen/build/USBFIX-FixMY-gen2-v0.4.7-unverified.bin
```

By default, the resulting `merged-0x4000-*.bin` is written under ignored
`2ndGen/build`. Its boot half must be compared again to the physical dump
before any SWD programming plan is chosen. The stock serial updater remains
the preferred path if a working application endpoint can be recovered.

The stock updater BIN in `../升级固件/USBFIX_V0.4.6.bin` is an application
payload plus a 16-byte descriptor, **not** a full flash or bootloader image.
Its payload belongs at `0x5000`, not at address zero. The exact recovery
command depends on the identified chip, probe, and flash tool; none is
specified until those are confirmed.
