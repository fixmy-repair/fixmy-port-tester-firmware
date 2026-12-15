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
has not been sent to the device. After the USART correction below, that
intermediate local updater file had 33,876 application bytes and SHA-256
`1823acd4b3af5884ea0bd2dab910635eb9d631e9bebbd06894c9b421b4c6d619`.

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

## Offline USART register and baud finding

Executing the supplied stock clock initializer and task-0 UART setup in
Thumb emulation exposes a further concrete mismatch. Stock writes its USART3
control word to `0x4002100C` (`CR1`) and leaves `0x40021010` (`CR2`) at zero.
At the stock-inferred 84 MHz PCLK1, its baud register is `0x09F3`.
The flashed standalone candidate wrote the control word to `CR2` and used
`0x0974` for baud. The receive/error path also addressed `CR2` as if it were
`CR1`. The source now uses the stock `CR1` address and reproduces the stock
BRR/CR1/CR2/CR3 register states at 48, 50, and 84 MHz in a direct
stock-versus-replacement Thumb test. The linked-image serial-ping check passes
with the corrected source. This mismatch can explain an absent application
UART response if the app started, but the physical MCU state and the cause of
the black screen remain unknown. The corrected image has not been flashed.

Executing stock receive callback `0xD9D0` also confirms that it extracts
bits 16–23 from the data register and sets `CR1` bits `0x88` after the parser.
The standalone receive path now reproduces that control-register side effect;
its focused and linked-image emulator checks pass. No board-level serial
waveform or recovery entry has been verified.

## Linked display startup check

The linked-image boot test previously stubbed the LCD hardware call. A new
emulation check now runs the actual SPI3 setup, LCD GPIO setup, reset toggles,
command/data transport, and complete LCD initialization from reset through
the first-page setup. With the SPI3 transmit-ready flag modeled as ready, it
completes all 33 commands and reaches the display-on command `0x29`.
Only elapsed delay loops and page drawing are bypassed. The stock delay
routine uses the same core-clock/10,000 loop pattern as the reconstruction.
This rules out an obvious integration break in the modeled LCD path; it does
not establish physical SPI status, display power, bootloader copy, or why the
flashed first candidate left the screen black. The revised image remains
unflashed pending a verified recovery path.

## Ordered clock initialization finding

The original clock driver reproduced stock's final registers but skipped
intermediate writes. A stock-versus-replacement MMIO trace exposed 46 writes
from the stock `0xC700` routine versus 33 in the replacement, including
temporary peripheral-gate writes and stepwise PLL-factor programming. The
driver now reproduces all 46 stock writes in order under both reset-like and
nonzero register seeds. The linked boot and full LCD startup emulator checks
also pass after the change. This is a concrete startup mismatch in the first
flashed candidate; its role in the black-screen failure remains unproven.

## Ordered GPIO startup finding

The original GPIO driver reproduced stock's final PA0/PB1/PB10 pin states,
but combined each pin's eight PCR field updates into one write. The stock
early-main path made 36 GPIO writes; the replacement made 15. The driver now
matches the complete ordered stock trace for early startup, task-start PB2,
and the LCD GPIO setup under zero and nonzero starting register states. This
could matter to the board's power latch, but has not been tested on hardware
and is not a proven explanation for the black screen.

## Low-voltage shutdown reconstruction

Stock task 6 requests shutdown when its filtered battery voltage is below
3.2 V and the PB10 charger input is high. The standalone model now latches
that request and the linked app invokes the same PB1/PB2 power-release path
used by its long-press shutdown. A stock-versus-replacement Thumb comparison
matches the condition across the 3.2 V boundary and with PB10 low. The
physical ADC scale and power-latch response remain unverified.

## Ordered USART3 pin setup finding

The stock UART initializer uses separate GPIO unlock cycles for PB12 and
PB13. It writes each function selector twice, clearing PFS bit 8 on the
second write. The first standalone image set both pins in one cycle and left
bit 8 unchanged. The replacement now matches stock's first nine ordered
clock-gate/GPIO writes under seeded register contents. The serial path has
not been tested on hardware since this correction, so the cause of the
black screen and missing `E1` reply remains unknown.

The stock USART3 initializer continues for 57 more MMIO writes. The former
replacement reached the final register state through a shorter sequence. It
now matches all 66 ordered writes, including register access widths, the
early error clear, the intermediate `BRR=0xFFFF`, IRQ priority byte write,
and three-stage receive enable. The linked boot and LCD startup emulator
checks pass with this revision. These checks do not show that the resident
bootloader accepted or ran the new application.

The preceding **offline, unflashed** replacement had 34,552 application bytes
and 34,568 updater bytes, SHA-256
`7637f8fc8570af762459152c53a98337777ed085506eb0a4f60c1577b2b53321`.
The packet plan has 177 frames. The linked boot and LCD startup emulator
checks pass, and `flash_image.py` validates the image in dry-run mode.
Do not mistake it for the 33,784-byte image sent in the failed transfer.

## PLL readiness mask finding

The stock clock code calls status source 2 when waiting for the PLL. Direct
execution of its status helper at `0x6018` confirms source 2 reads bit 5 of
`CMU_STATUS` (`0x4005403C`); bit 6 corresponds to source 3. The first flashed
replacement checked bit 6 for PLL readiness. If the physical tester reports
only the XTAL and PLL bits (`0x28`), that replacement cannot progress through
clock startup, before USART and LCD setup. Prior emulators had seeded all
status bits, masking the error. They now seed only `0x28`, and the stock and
replacement clock traces, linked boot, and linked LCD startup checks pass.
The stock XTAL helper also continues after `0x1000` polls without readiness;
the replacement now matches that behavior. This is a plausible explanation
for the black screen, but cannot be verified on hardware until the tester can
be recovered. The bootloader remains unread; do not send another update
command without a verified recovery path.

`recovered/test_first_flash_clock_failure.py` rebuilds the **exact transmitted
image** and verifies its recorded SHA-256 before executing its clock routine.
With only the real XTAL and PLL bits set (`0x28`), that image returns setup
failure and does not select the PLL. With XTAL and bit 6 set (`0x48`), it
incorrectly returns success and selects the PLL. This confirms the bug in the
bytes sent to the device; it does not prove what status bits or program
counter the physical MCU had after the transfer.

The later **offline, unflashed** replacement had 34,552 application
bytes and 34,568 updater bytes; its SHA-256 was
`1cfc0431be8d685df6ffcb58093259befd78857873a4611c67c304f431723cb1`.
The packet plan had 177 frames.

The current **offline, unflashed** replacement includes the reconstructed
summary page and its navigation. It has 35,680 application bytes and 35,696
updater bytes, SHA-256
`550745d0a0f02b79ec7013ca804f1460fe7934c78287927692c3349c3c45aa0d`.
The dry-run packet plan has 183 frames; `flash_image.py` validated it without
opening a serial port. The linked-image emulator reaches the idle loop,
finishes a simulated test, cycles through Type-C/HDMI/raw/summary views, and
returns to the stored result. These offline checks do not verify physical
startup or bootloader recovery.

After the user unplugged the black-screen unit, held power while reconnecting,
and reported that the screen remained black, COM19 still enumerated as CH340.
The read-only `E1` test sent `A5 E1 00 00 D6 AD` and received no reply. No
further update or flash command was sent.

The subsequent summary-layout revision remains **offline and unflashed**. The
stock `0xA56C` renderer and the replacement now produce the same contact
names and positions in the normal and abnormal lists for mixed Type-C and
Lightning results under Thumb emulation. The current updater image has 35,964
application bytes and 35,980 total bytes, SHA-256
`fc287555f87d8a0d6a1c06c079279fe51bea6289574dadc6824c966fe54255ec`.
The updater dry run validates 184 frames without opening COM19.
