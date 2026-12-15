# Second-generation firmware reconstruction

## Standalone scan source

`scan_model.c` and `scan_model.h` are portable source for the recovered stock
Type-C scan selector, result-slot order, ADC arithmetic, count-to-voltage
scaling, scan-tick order, and five-sweep Type-C result finalization. They are the beginning
of a standalone replacement, separate from the
stock-binary diagnostic below. The selector function returns the six stock
GPIO write choices in bit order PA8, PB15, PB14, PC13, PC14, PC15; it does
not drive those pins. The ADC function accepts conversion counts and does not
initialize the ADC or its stimulus circuit.

`test_scan_model_emulated.py` compiles this source for Cortex-M4 Thumb and
executes it beside the stock routines in Unicorn. It compares all 20 GPIO
write patterns, result destinations, and arithmetic paths, six synthetic
ADC conversion counts, seven representative classification cases, and all
20 finalized Type-C slots with numeric, ground, and accepted or anomalous
open results. It also compares 22 consecutive scan ticks and the stock
five-sweep collection and completion cycle. The classifier comparison does not yet cover every
floating-point boundary or NaN behavior. The Type-C accepted-open rule is
explicitly kept out of the HDMI diagnostic, which needs measured HDMI
reference behavior. This is an
executable comparison with the supplied
firmware; it cannot establish the physical HDMI contact map or validate analog
accuracy on the tester.

`scan_gpio.c` configures the six selector pins and applies the selector to
the stock GPIO set/reset registers. `test_scan_gpio_emulated.py` compares
configuration and ordered selector writes with the stock binary for every
position. `scan_adc.c` configures ADC1 channels 2–7, reads six
conversion counts, and scales them to volts. `test_scan_adc_emulated.py`
checks its register path and compares values with the stock measurement
service. `scan_scheduler.c` initializes the ADC before selector GPIO, then
samples every 10 stock timer ticks and advances the selector every 50 ticks.
At a shared deadline, the ADC sample runs first. Its emulator check verifies
the cadence and that the next selector step stores the previously selected
contact's value. A conversion timeout leaves the selector on its current
contact so a later successful read can retry. All three modules have
mockable register buses or state;
none has been run on the physical second-generation tester. The wall-clock
duration of one stock timer tick is not yet confirmed.

`timer4_tick.c` configures the stock TIMER4 period and IRQ0 source, and its
IRQ service clears the hardware flag and increments a caller-owned tick
counter. `test_timer4_tick_emulated.py` compares its register end state and
IRQ acknowledgement with stock code. `keys.c` configures the three active-low
inputs (PA0, PA1, and PB0), reproduces the stock 14-byte key records and
debounce transitions, and consumes event codes 1–3. Its emulator
test compares each state and input level with the stock key tick routine.
`timer4_tick_service_keys` combines the timer acknowledgement, key update,
and scheduler counter in the stock IRQ order; the combined path also matches
a stock interrupt in emulation. The app must install its IRQ0 vector before
enabling this timer. Key-event meanings and UI navigation remain to be wired
into a complete replacement.

`key_actions.c` reconstructs the stock callbacks for all three buttons:
manual Type-C and Lightning test requests, long-press result requests, and
the first button's power request. All twelve key/event pairs match the stock
flags and page/mode calls in emulation. `test_flow.c` reconstructs the
task-5 transitions for manually requested tests and completed scans. Fifteen
stock cases match the resulting state, request flags, test starts, page
changes, scan mode, and shutdown request. Automatic insertion is handled by
the separate `presence.c` model. These modules do not yet drive the display,
start the physical scanner, or power down the tester; their output actions
need integration into the standalone application.

`clock_tree.c` reconstructs the stock bus-divider, PLL, flash wait, and clock
source sequence. Its emulator test compares all 46 ordered MMIO writes and
final registers with stock code under two initial register states. Direct
execution of the stock status helper confirms XTAL ready at bit 3 and PLL
ready at bit 5 of `CMU_STATUS`; bit 6 is another source. The XTAL helper
continues after `0x1000` unsuccessful polls, while a PLL timeout leaves the
previous clock source selected. The first hardware-flashed replacement
incorrectly watched bit 6, which may explain its black screen. The derived
168 MHz core and 84 MHz PCLK1 inputs still need physical confirmation.

`board_gpio.c` reconstructs the stock early PA0/PB1/PB10 GPIO setup and the
PB1/PB2 level sequence around task start. It also reads the PA0 button input.
Its emulator test compares the stock early-main path and later PB2 setup,
including every ordered GPIO register write. Stock updates each PCR field
separately before changing the power-latch output; the replacement now does
the same.
The stock shutdown entry sets PB1 and resets PB2; `gen2_board_power_release`
now reproduces those writes and checks their register effects against the
stock routine in emulation. Their physical latch behavior still needs a
board test. Buzzer, display, and other task GPIO are outside this module.

`lcd_init.c` reconstructs the stock LCD reset sequence, command/data stream,
delays, and rotation byte. Its compiled Thumb path matches all 138 stock
initialization callbacks for each of the four rotation settings in emulation.
`lcd_transport.c` reconstructs SPI3 byte transfer, the PB8/PB5 command and
data control order, and pixel byte streaming. The byte writer matches the
stock SPI3 TX-ready path and the command/data and stream call order under
emulation. A bounded wait returns failure if TX never becomes ready; LCD
initialization stops when a command or data callback fails. The SPI3 register
setup in `lcd_spi_startup.c` now reproduces stock `0xBB1C`'s 67 ordered
clock, PB6/PB7, SPI3, and peripheral/DMA register writes. The emulator test
matches the complete stock write trace from zero, all-one, and mixed starting
register states. `gen2_board_gpio_lcd()` configures PB9, PF2, PB8, and PB5
in stock order; its ordered write trace and final pin registers match stock
from zero and all-one starting states. These pieces are connected by the offline standalone
`gen2_main`, but frame drawing and board behavior still need validation. The
command stream alone does not identify the LCD controller with certainty.

`lcd_draw.c` reconstructs the stock address-window routine (`0x9824`) and
solid RGB565 rectangle path (`0x9A40`). It applies the stock rotation offsets
and streams pixel data in bounded chunks, avoiding stock's 136 KiB scratch
buffer. All four window rotations and the rectangle byte order match stock
under Thumb emulation. The page renderers below use this primitive.

`lcd_hardware.c` composes SPI3 startup, LCD pin setup, transport, delays, and
the initialization command stream. The direct transport now drives PF2 at the
stock GPIO set/reset addresses as well as PB pins. The composed module links
into the guarded application scaffold but has not been run on the tester.

`extract_fonts.py` deterministically extracts the stock 6x12, 8x16, 12x24,
and 16x32 ASCII tables from the supplied BIN into `stock_fonts.inc`, after
checking its SHA-256 and the contiguous table boundaries. `lcd_text.c` draws
opaque and transparent text with the stock bit order. The emulator compares
all four sizes' opaque pixel colors and the transparent pixel coordinates
against stock code. These fonts and text routines are now included in the
standalone link scaffold. `gen2_lcd_format_voltage3()` reproduces the stock
four-digit, three-decimal output for measured values checked against the
original numeric renderer. Some stock artwork and page transitions still
need reconstruction.

`summary_page.c` adds a local result summary and initial ready page at the
stock page-1 position. It counts result states 0 and 2 as normal and states 1
and 3 as faults, then lists both groups using the stock Type-C and Lightning
signal names. The Type-C and Lightning list coordinates and text sizes match
the stock renderer at `0xA56C` in Thumb emulation; the banner, frames, and
count artwork are local. The
linked app now boots to that ready page. A Type-C result long press cycles
through the dedicated HDMI pin and raw views to the summary; another long
press returns to the stored Type-C result. The stock task-5 page-state check
uses whether the summary is visible, which fixes the earlier unreachable
summary transition. The linked-image emulator checks the full navigation
sequence. The summary artwork and physical screen behavior are not yet
validated on a tester. The classifier also matches the stock routine on both
sides of its 0.08 V, 0.20 V spread, and 3.0 V thresholds in emulation.

`type_c_page.c` reconstructs the stock Type C Result layout at `0xAB6C`:
twenty independent scan slots, reversed ordering on the right, four fixed
GND labels, and the stock numeric, OL, and GND state colors. Its row labels
and state text are compared against execution of the supplied stock Thumb
routine. The center connector and status icons use drawn shapes because
their stock bitmap assets have not yet been recovered. Emulating the stock
startup data decompression resolves the connector and status bitmap pointers
to flash `0x6D480`, `0x70DD0`, and `0x70F38`, all beyond the supplied updater
BIN. The replacement does not read those flash locations. The renderer
links into the guarded application scaffold; no physical display test has
been run on this board.

`scan_model.c` and `scan_scheduler.c` now retain the stock's seven separate
Lightning readings from ADC channel 7 at scan positions 13–19. The
Lightning five-sweep finalizer classifies each contact, accepts OL for
slots 2, 3, and 6, and restarts collection when any slot's spread exceeds
the stock 0.20 V threshold. The slot map, finalizer states, and unstable
retry were checked against stock Thumb execution. `lightning_page.c`
reconstructs the stock Lightning Result labels, positions, and state colors;
its central bitmap is drawn from local shapes because the original is at
flash `0x7111C`, outside the supplied updater BIN. The page has not been
run on the physical tester.

`hdmi_page.c` composes a standalone two-column HDMI diagnostic screen from
the 20 recovered scan slots. It shows S01–S20, stock result states,
three-decimal saved averages, a raw-average view, and an explicit pending-map
notice. It also has a connector-oriented 19-pin view driven by
`hdmi_pin_map.c`. The user's updated contact checks, with the breakout logo
facing the tester screen, report B02–B09 for HDMI pins 1–8, A11–A04 for
pins 11–18, and A02 for pin 19. HDMI pins 9 and 10 have no confirmed scan
contact and display `?`; their proposed GND contacts remain guesses. The
S01–S20 view remains available for
checking raw channel behavior. This is a provisional map, not a verified
HDMI pinout or HDMI pass/fail scale.
Its painter plan is checked in Thumb emulation for all 20 rows, state colors,
raw values, early failure, and the mapped page's reported positions. The
direct LCD drawing path has not yet run on the physical second-generation
board.

`presence.c` reconstructs the stock insertion detectors and edge order. It
tests all twenty Type-C scan results and seven Lightning results against a
3.0 V threshold, handles a Type-C edge before a simultaneous Lightning edge,
and leaves the deferred Lightning edge for the next poll. Its compiled Thumb
code was compared with the stock detectors and insertion handler for nine
offline scenarios, including both insertion and removal. A Type-C or
Lightning insertion asks the caller to start the corresponding test; it is
not an HDMI contact or diode classification rule. The display and test-start
actions are still to be wired into a standalone application.

`app_startup.S` and `app.ld` define the standalone application's vector table
at `0x5000`, reset-time RAM initialization, and a flash boundary at
`0x28000`. `gen2_app.c` now connects the recovered clock, scan, key, display,
presence, and application-side update modules in a standalone candidate. The
layout test checks the vectors, executes reset to the main handoff, and
confirms the linker rejects an image that enters the updater staging area.
`build_standalone.py` produces an unverified updater BIN under ignored
`2ndGen/build/`; it never opens a serial port or flashes hardware. The
first candidate was transferred to the second-generation tester on 2026-12-14
but left a black screen and no serial reply after power-on; see the
[hardware flash record](../hardware/flash-validation.md). Its startup, scan,
button behavior, and bootloader acceptance remain unverified. The long-press
shutdown now applies the stock PB1/PB2 release levels before waiting for PA0
release and a fallback MCU reset; its physical power-latch behavior remains
unverified. The reset handler explicitly enables FPU access before hard-float
C code, including when the resident bootloader leaves CPACR disabled. After
the failed boot check, it also gained the exact five-write SRAM3 wait-cycle
sequence from the stock reset handler. This revised source passes the reset
emulator check but has not been transferred to the tester.
The flashed build also used the system handler priority address for USART3's
IRQ1; `usart3_startup.c` now writes the proper NVIC priority register. This
correction passes the USART startup and linked boot emulation checks, and is
likewise untested on hardware.
Stock task-0 execution also exposed an incorrect USART3 control-register
offset and baud value in the flashed build. The startup and receive path now
use `CR1` at `+0x0C`, and the 84 MHz baud value matches stock `0x09F3`.
The corrected 48, 50, and 84 MHz register states match stock in Thumb
emulation; this is not a physical serial-link validation.
The PB12/PB13 UART pin setup now also follows stock's separate unlock cycles
and second selector write that clears PFS bit 8. Its first nine MMIO writes
match a seeded stock trace; the initial flashed image lacked those writes.
The USART control, baud, interrupt-route, and receive-enable sequence now
matches all 66 stock task-0 MMIO writes with their access widths. In
particular, `CR1` error bits are cleared before baud configuration, and
receive is enabled after the OTA runtime and IRQ handler are ready. This
still needs a physical serial test after recovery.
The stock receive callback extracts the incoming byte from data-register
bits 16–23 and sets `CR1` bits `0x88` after dispatch. The standalone UART
handler now matches those observed actions in a focused Thumb check.
`battery.c` now reproduces the stock ADC5 filter, PB10 charging animation,
and battery icon levels. Its numeric result matches the stock callback in
Thumb emulation, and the linked app uses it on Type-C and Lightning pages.
Level changes redraw only the icon so charging animation does not repaint
all test results every 500 ticks.
The stock low-voltage shutdown condition is now matched at the filtered
3.2 V boundary, and the linked app invokes its power-release path on request.
The physical ADC scale and power-latch response remain unverified. See
[`../recovered/battery-map.md`](../recovered/battery-map.md).
`buzzer.c` reproduces the
stock PB4 output configuration, TIMERA1 IRQ6 setup, and one-in-ten active-low
tone pattern. Type-C and Lightning test starts request a 300-tick sound
without blocking the scan. The linked-app emulator checks the timer route,
IRQ vector, sound request, and PWM writes; the audible output and duration
remain unverified on hardware. The register trace is documented in
[`../recovered/buzzer-map.md`](../recovered/buzzer-map.md).
The application now starts its UART updater and enables its receive IRQ
before ADC and LCD initialization. If later setup fails, it stays powered
in a wait loop with serial recovery available. A clock or UART startup
failure remains outside that recovery path. `test_standalone_boot_emulated.py`
executes the linked candidate through clock, GPIO, ADC, USART, and TIMER4
setup and reaches the idle-loop `WFI`.
It then simulates timer deadlines and ADC samples through a complete
five-sweep Type-C test, checks the automatic insertion path and saved
voltage, switches to the dedicated HDMI page, retests back to that page,
retains the completed reading and HDMI page after a simulated unplug,
then performs a manual seven-channel Lightning test and toggles its summary
and result page with a long press. It also receives an `E1` ping through the
linked USART interrupt. A second run
forces LCD initialization to fail and confirms `E1` still works from the
serial recovery loop. It stubs LCD
hardware initialization and drawing because their byte streams are checked
separately. This confirms composition in a mapped MMIO model, not physical
analog readings, display timing, interrupt delivery, flash programming, or
bootloader acceptance.

`test_lcd_hardware_emulated.py` runs the linked reset and peripheral setup
through the actual LCD SPI/GPIO buses. With simulated SPI3 transmit-ready
status, it reaches the first-page setup, sends the full initialization byte
stream, and observes the final display-on command. It bypasses only elapsed
delay loops and page drawing. This closes the earlier gap where the linked
boot test always stubbed LCD hardware initialization. The stock delay at
`0x6E10` also divides the core-clock value by 10,000 and loops once per
requested tick, matching the replacement's delay structure. Neither check
establishes whether the physical LCD or MCU reached this path after flashing.

Run the complete offline firmware checks with:

```powershell
python -m unittest discover -s 2ndGen/firmware -p 'test_*.py' -v
```

The model test requires GNU Arm Embedded Toolchain and Python Unicorn. It
produces only an ignored ELF in `2ndGen/build/`; it never accesses a COM port.

`ota_model.c` and `ota_model.h` reconstruct the application-side packet CRC,
UART packet framing and command filter, staged-image CRC, byte checksum, and
eight-byte boot-record preparation. The
boot-record CRC deliberately uses the stock routine's low-16-bit image length,
while the record stores the full 32-bit length. The new preparation function
returns failure without changing its output unless the staged byte count and
descriptor checksum match and the application fits below `0x28000`. The stock
application sets its ready flag before checking the final checksum; a future
standalone updater must use this stricter gate before writing `0x7F000`.
`test_ota_model_emulated.py` compares the packet and staged CRCs against stock
Thumb routines, feeds valid and damaged UART byte streams through both
parsers, checks the stock image's predicted boot record, and checks checksum
and size rejection. The standalone parser uses a 16-bit byte count so a
maximum-length frame cannot wrap its index; the stock parser uses an 8-bit
count. It cannot validate the resident bootloader or flash write behavior.
The model itself has no UART peripheral, command dispatch, flash erase/write,
or reset code; the separate runtime and driver modules below add those pieces.

`ota_session.c` and `ota_session.h` now model the update command decisions for
`F0`–`F5` without touching flash. They split each staging, erase, and boot
action into a plan and completion: a failed flash operation leaves the stage
cursor unadvanced, an `F4` checksum error leaves boot commit disabled, and a
failed `F0` erase invalidates any previous ready state. The model checks the
16-byte descriptor and limits the application to the `0x5000–0x27FFF` span.
These checks are deliberately stricter than parts of the stock dispatcher.
The runtime and driver modules below supply the HC32 flash and UART path,
but startup, hardware reset behavior, and the bootloader's acceptance rules
still need verification. `test_ota_session_emulated.py` drives the
complete vendor packet plan through the compiled model and compares eight
immediate ACK/error cases with the stock dispatcher under Unicorn stubs. It
also checks that a bad final byte sum never authorizes `F5`.

`ota_flash_plan.c` and `ota_flash_plan.h` add the stock 8 KiB staging-block
sequence through abstract erase/write callbacks. They request erases only for
`0x28000–0x4BFFF`, buffer incoming data across block boundaries, pad the last
program write to a four-byte boundary with `0xFF`, and send an eight-byte boot
record only to `0x7F000`. A failed callback aborts the writer; the command
model invalidates its session on a hardware failure. The callback contract
requires the future HC32 driver to verify erases and programmed words.
`test_ota_flash_plan_emulated.py` runs the supplied stock image through the
packet plan, command model, staging buffer, byte checksum, boot-record
preparation, and emulated flash callbacks. It compares the staged payload
byte for byte, checks every erase/write address, and checks the boot record.
This is an **offline simulation**. It does not execute a physical EFM write,
test reset timing, or establish bootloader acceptance.

## Stock-image diagnostic

`build_probe.py` compiles a flash-only Thumb extension and packages an
**unverified, offline** updater image in ignored `2ndGen/build/`. It is a step
toward the dedicated HDMI page, not the final HDMI firmware.

The extension uses the stock 20-channel scanner and stock UART updater. Three
verified Thumb call sites are changed: button 1 tap cycles the stock Type-C,
HDMI classified, and HDMI raw-average views; Type-C drawing selects the
appropriate view, and the existing page-state byte carries that selection
through a Type-C retest. Button 1
long-press behavior and buttons 2 and 3 still use the stock handlers. No new
runtime global RAM is allocated; the stock startup uses compressed RAM
initialization and fills the available application RAM up to its initial stack
boundary.

The diagnostic shows scan channels `S01`–`S20` and their stock-computed
measurement results. The
channel numbers are **not HDMI pin numbers**. The adapter-to-channel map needs
the planned grounded-contact measurements on this second-generation tester.
It preserves the stock result states: a number for a measured voltage, red
`OL` for an anomalous open, blue `OL` for an accepted open, and red `GND` for
a ground reading. These are the stock Type-C classifications and are **not**
validated HDMI pass/fail judgments. The current build has not run on a
device, and its display and key-event behavior are unverified. The bootloader
below `0x5000` also remains unread.

The raw-average view displays the stored five-sample voltage for all 20 scan
channels, even when the stock Type-C classifier would show `OL` or `GND`.
Its channel label is red for stock states 1 and 3, blue for state 2, and black
for a numeric result. This helps isolate which scan channel changes when one
breakout contact is grounded; it does not establish a safe or expected HDMI
voltage. Button 2 starts the stock Type-C retest, then the selected view
returns. The displayed average remains from the previous test until a new
test finishes.

Build and check offline:

```powershell
py -3.13 2ndGen\firmware\build_probe.py
py -3.13 2ndGen\firmware\test_probe_image.py
py -3.13 2ndGen\firmware\test_probe_emulated.py
```

The builder requires GNU Arm Embedded Toolchain, and the static check also
requires Python Capstone. The builder verifies the exact stock
image hash and hook bytes before writing an output. It has no serial or flash
capability. Its static test confirms the stock payload differs only at those
three call sites before the extension, and the complete image fits below the
OTA staging address `0x28000`.

The stock numeric drawing routine receives a float in VFP register `s0`.
The extension therefore compiles for the Cortex-M4 single-precision hard-float
ABI; integer-only calls retain the normal register convention.

`emulate_probe.py` runs the compiled extension and the stock `show_page(3)`
path in Unicorn, with hardware-facing UI primitives stubbed. Its tests check
three-view cycling, persistence through a retest, 20 channel rows, all four
stock result states, raw averages for classified states, and the voltage passed
in `s0`. It also executes the stock scan
selector and result store, checking all 20 GPIO patterns, result slots, the
three ADC arithmetic paths, and counter wrap. A seeded five-sample scan runs
through the stock finalizer and confirms each of the four visible result
states reaches the diagnostic renderer.
They do not simulate the tester's ADC, physical pin wiring, resident
bootloader, or LCD hardware. The emulator requires Python Unicorn; this
workspace also has a local copy in the ignored root `build/tools` directory.

## HC32 flash controller reconstruction

`ota_efm_hc32.c` supplies the flash callbacks expected by
`ota_flash_plan.c`. The stock image uses EFM at `0x40010400`; its register
offsets, unlock keys, program and erase modes, and ready flag match the local
Xiaohua HC32F460 device header and BSD-licensed driver. This implementation
only permits erasing 8 KiB sectors from `0x28000` through `0x4BFFF`, writing
aligned words in that staging range, or writing the eight-byte boot record at
`0x7F000`. It checks EFM status and readback, restores the cache setting, and
locks the EFM registers after each operation. The direct hardware bus saves
`PRIMASK`, masks interrupts across each erase or write transaction, and
restores the saved state on success and failure; the mock bus tests the
paired entry and exit callbacks. It exposes no chip erase or
application/bootloader erase path.

`test_ota_efm_hc32_emulated.py` executes the target Thumb code against a
mocked EFM bus, covering erase/write success, address rejection, a busy
timeout, and readback failure. The production `ota_hc32_direct_bus()` uses
volatile memory access but has **not** been run on this second-generation
unit. The exact MCU marking is unavailable because the case has not been
opened. The standalone candidate still needs hardware confirmation; this
module alone does not establish a working update path.

`ota_runtime.c` connects the byte-stream parser, F0–F5 session decisions,
8 KiB staging writer, staged checksum, boot-record preparation, and flash
callbacks. It returns a complete six-byte ACK packet to the caller; after a
successful F5 it sets `reset_after_ack`, so the application must transmit the
ACK before rebooting. CRC-invalid packets cannot trigger an erase. A target
application should keep the roughly 8.5 KiB runtime object in static RAM,
point `staged` at flash `0x28000`, and supply a UART byte feed and reset
handler. `test_ota_runtime_emulated.py` runs a full image transfer, bad-CRC,
E1 ping, and failed-program path in Thumb emulation. It also sends every
packet of the current standalone BIN and the complete 66,404-byte stock
application through the updater, checks each ACK, verifies all staged bytes
and the stock-image boot record, and confirms that the mapped boot region
remains untouched. A separate byte-feed test sends 200-byte vendor data packets
through the same parser the USART interrupt calls. UART registers, power
control, bootloader acceptance, and recovery are still unverified.

The stock application's `F2` dispatcher also returns its accepted-descriptor
status `0x82` for the current standalone updater BIN in offline Thumb
execution. This confirms the application-side descriptor check; it cannot
confirm that the unread resident bootloader will copy or start the image.

On 2026-12-14, the full offline firmware suite completed with exit status 0:
`py -3.13 -m unittest discover -s 2ndGen/firmware -p "test_*_emulated.py"`.
It exercises stock-versus-replacement Thumb paths and linked application
flows, while leaving physical boot, analog readings, and the resident
bootloader unverified.

`usart3_link.c` adds a target-side register transport for the stock
application's USART3. It accepts RX bytes, feeds `ota_runtime`, sends complete
ACKs with bounded transmission-complete polling, clears receive errors, and
can request a Cortex-M reset only after the final ACK. Its direct bus uses
volatile register access; `test_usart3_link_emulated.py` exercises the target
Thumb code with mocked USART status/data registers. `usart3_startup.c` adds
the stock-derived PB12/PB13, USART3, clock-gate, and IRQ1 register setup,
using an explicit PCLK1 frequency for the 1 Mbaud divider. It leaves IRQ1
disabled until the caller installs a vector that invokes `ota_usart3_service`.
`test_usart3_startup_emulated.py` checks its 48 and 50 MHz configurations and
its invalid-clock path. These modules are linked into the standalone
candidate but have not been tested on the physical board.
