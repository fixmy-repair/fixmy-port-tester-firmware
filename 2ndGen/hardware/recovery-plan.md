# Recovery plan for the second-generation tester

The first standalone application transfer received all stock updater ACKs,
but the tester now has a black screen and does not answer the application-side
`E1` serial ping. COM19 is the CH340 USB-to-UART bridge and can remain visible
even when the MCU application is not running. No further `F0`–`F5` commands
should be sent unless a working updater endpoint is identified.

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
python 2ndGen/recovered/analyze_flash_dump.py 2ndGen/build/dump-a.bin 2ndGen/build/dump-b.bin
```

The analyzer refuses truncated or differing dumps. It reports boot-region
hash, application vectors, boot-record fields and CRC, and exact/prefix
matches of both stock and failed images in the application and staging
regions. It does not write the tester or prepare an erase command. The
synthetic-dump checks are in `../recovered/test_analyze_flash_dump.py`.

The local HC32F460 EFM header defines flash sectors as `0x2000` (8 KiB).
Application base `0x5000` is **inside** the sector `0x4000–0x5FFF`. Thus a
sector erase intended for the first application bytes would also erase
bootloader bytes `0x4000–0x4FFF`. A blind SWD write of the stock application
at `0x5000` would violate the bootloader-preservation requirement. Recovery
must first establish whether the resident bootloader has its own entry path;
if programming that overlapping sector is unavoidable, a verified full-flash
backup and a carefully checked merged-sector restore are prerequisites.

The stock updater BIN in `../升级固件/USBFIX_V0.4.6.bin` is an application
payload plus a 16-byte descriptor, **not** a full flash or bootloader image.
Its payload belongs at `0x5000`, not at address zero. The exact recovery
command depends on the identified chip, probe, and flash tool; none is
specified until those are confirmed.
