# Stock USBFIX V0.4.6 function map

Addresses below are absolute flash addresses for the application linked at
`0x5000`. Names are inferred from calls, constants, and strings in the supplied
image. The [decompilation](USBFIX_V0.4.6.decompiled.c) is exploratory
pseudocode, not source ready to compile.

| Address | Inferred role | Evidence |
| --- | --- | --- |
| `0x05294` | reset/startup | application reset vector `0x05295`; writes system registers |
| `0x05FB8` | ADC measurement service | reads six conversions and scales counts by 3.305/4096 |
| `0x0A32C` | Lightning result drawing | title, 7 result rows, display primitives |
| `0x0AB6C` | Type-C result drawing | title, two banks of 10 result rows, 240×284 canvas |
| `0x0E54C` | classify pin reading | five-sample standard deviation and 3.0 V / 0.08 V cutoffs |
| `0x0E608` | serial CRC16 | called by send and receive packet paths |
| `0x0E648` | staged-image CRC16 | scans staged bytes and appends `0x7C` before returning 16 bits |
| `0x0E7D0` | erase flash sectors | rounds up by 8 KiB and calls erase for each sector |
| `0x0E832` | write flash words | loops through 32-bit words and verifies them |
| `0x0E8C0` | navigate/draw current page | cases for welcome, summary, testing, Type-C, Lightning |
| `0x0EAE0` | button 1 event | tap logs; long press sets a flag |
| `0x0EB78` | button 2 event | tap starts Type-C test |
| `0x0EC20` | button 3 event | tap starts Lightning test |
| `0x0F874` | send serial packet | loops through framed bytes on USART |
| `0x0F8A4` | commit update boot record | writes to `0x7F000` only when session flag is set |
| `0x0FD1C` | scheduler loop | invokes seven initialized task callbacks by period |
| `0x0FD68` | tail-plug state machine | handles insertion changes, test flags, and result pages |
| `0x10244` | scan scheduler callback | advances the 20-position selector |
| `0x10294` | finish Type-C samples | 20 positions × five samples, average, classify |
| `0x10678` | serial byte parser | recognizes `A5` frame and dispatches `E1`, `F0`–`F5` |
| `0x1079C` | update command handler | erases staging, handshakes, stages data, finalizes, reboots |
| `0x1096C` | insertion change detector | compares any-pin-below-3 V state with prior state |
| `0x10B60` | select next Type-C position | 20 scan positions via GPIO settings |
| `0x110C4` | store Type-C measurement | maps 20 positions to display/sample slots |
| `0x11310` | send updater ACK | constructs `A5` serial response |
| `0x11394` | reset updater session | clears staging buffer/state |
| `0x113C0` | stage updater data chunk | writes into 8 KiB staging buffer and flushes sectors |
| `0x1146C` | stage final updater chunk | CRC/checksum metadata and final stage write |

The stock application responds to `F0` frame `0x5A` by erasing `0x24000`
bytes starting at `0x28000`. The updater sends 200-byte chunks after an image
descriptor accepted with `F2`; `F4` finalizes, and `F5` sets a boot record and
resets. The boot code that consumes the record is outside this BIN. A probe of
`F0`, `F1`, and `F5` on the connected tester received stock ACKs; no image
descriptor or data was sent. `F0` still erased the staging region.
The `F4` final-chunk routine sets the record-ready flag before the staged
byte-sum comparison. Sending `F5` after an `F4` checksum failure may therefore
commit a boot record; bootloader-side validation remains unknown.
The CRC16 stored in the boot record is distinct from the updater BIN's
descriptor CRC32, which is calculated by the PC updater.

The 20 measured Type-C positions appear individually addressable. This is
consistent with the user's photo and with the goal of displaying separate
values for HDMI contacts mapped through the breakout. The HDMI-to-Type-C
physical mapping and its orientation on this tester still need validation.
The [scan-to-display map](scan-map.md) identifies each result slot and the
stock label associated with it.
