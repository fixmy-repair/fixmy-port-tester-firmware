# Second-generation hardware flash validation

## 2026-12-14: first standalone application transfer

The user confirmed that the second-generation YCS tester was connected as
COM19 in its normal powered-on state. Windows reported `USB-SERIAL CH340`
(`VID:PID=1A86:7523`). Before the transfer, its application responded to the
`E1` communication test with status `0x00` at 1,000,000 baud.

The candidate was built from `firmware/build_standalone.py` and validated by
`protocol/ota_plan.py`:

- File: `build/USBFIX-FixMY-gen2-v0.4.7-unverified.bin`
- SHA-256: `c71d9ab0c65591aa554ba1c95bbcdf7987c1d3d3b271adaa4657e12bb12ea0c2`
- Application payload: 33,768 bytes, linked at `0x5000`
- Total updater file: 33,784 bytes
- Packet plan: 173 frames (`F0`, `F1`, `F2`, 168 `F3`, `F4`, `F5`)

This SHA-256 identifies the **flashed** bytes. The same ignored build filename
was later overwritten by a revised candidate; compare hashes before using a
local file as evidence of what was sent.

`protocol/flash_image.py --port COM19 --flash` received every expected ACK,
including success for the final `F4` verification and `F5` reboot. The
transfer finished in about three seconds. A subsequent `E1` ping on COM19
timed out. The user pressed the power button and reported that the screen
stayed black. They then unplugged the USB cable and reconnected it while
holding power for about five seconds. COM19 reappeared, but `E1` still timed
out. The user confirmed the screen remained black after that attempt.
The candidate has **failed its first hardware boot check**; a packet ACK does
not establish that the resident bootloader copied or ran the new application.

The supplied updater file contains only the replacement application and its
descriptor; it does not contain bootloader bytes. The transfer did not read
back flash, so it cannot independently prove the resident bootloader contents
or that the candidate is recoverable after a failed boot. Do not publish this
build as a verified release. No further update command should be sent until
the current application or another recovery path responds.

## Offline startup finding after the black screen

The stock reset handler at `0x5294` writes unlock values `0x77` to the SRAM
controller at `0x40050804` and `0x4005080C`, writes `0x1100` to `0x40050800`,
then writes lock values `0x76` to the first two addresses. The local HC32F460
platform startup contains the same sequence and describes it as the SRAM3
wait-cycle setup. The flashed standalone candidate omitted it. The source
now performs those writes before C startup, and the reset emulator check
passes. This is a plausible cause of the black screen, **not a proven cause**:
the serial link cannot observe where the MCU stopped. The revised candidate
has not been sent to the device. After the USART correction below, the
current rebuilt local updater file has 33,812 application bytes and SHA-256
`661969842acafb42b29a02cb0f84bd16da58f9fc299c8cb46921260da754d4dd`.

## Offline USART interrupt finding

The first candidate also wrote the USART3 interrupt priority to
`0xE000ED18`, which is in the system handler priority block, instead of
NVIC priority register `0xE000E400`. The local CMSIS Cortex-M4 header places
`NVIC->IP[0]` at that latter address; stock task-0 disassembly also takes the
`0xE000E400` path for nonnegative IRQ slot 1. `timer4_tick.c` already used it.
The USART source now targets `0xE000E400`, and its Thumb emulator check also
asserts that `0xE000ED18` is left unchanged. This is a real register-address
error in the flashed source, but it does not by itself prove why the screen
stayed black or the serial ping failed. No revised image has been sent.
