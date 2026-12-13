# Buildable firmware reconstruction

[`ycs_frame.c`](src/ycs_frame.c) is a native Cortex-M4 C reconstruction of
the serial frame format found in the supplied image. It checks the `0xDA`
marker, 16-bit little-endian payload length, and XOR check byte; it also
encodes responses. Its field positions match firmware functions `0x1D094`,
`0x102EC`, and `0x1D194` and were confirmed by a read-only information query
to the connected device.

[`ycs_stream.c`](src/ycs_stream.c) reconstructs the byte-stream state machine
at image address `0x1031C`: it accepts models 1–4, commands 1–8, and payloads
up to `0x500` bytes. Its storage is sized for the full allowed frame, so it
does not reproduce the original parser's apparent buffer-size mismatch.
The CDC OUT ring is also enlarged from the original 924 bytes to 2048 bytes,
so it can hold a complete 1288-byte maximum frame. After linking,
`python firmware/test_usb_receive.py` runs the compiled CDC ring and parser
in a Thumb emulator with leading noise, a maximum frame, and a corrupt frame
followed by recovery.

[`ycs_command.c`](src/ycs_command.c) constructs the observed 92-byte identity
reply for model 1, command 4. It also generates the recovered model 1,
command 1 `OY` reply. That command resets the separate input mode timer and
increments the original initialized byte counter by 50; the counter's
consumer remains unidentified. [`ycs_device_id.c`](src/ycs_device_id.c) reads
the MCU's three unique-ID registers and formats them as 24 uppercase hex
characters, matching image addresses `0x13140` and `0x1353A`.
[`ycs_update_protocol.c`](src/ycs_update_protocol.c) separately reconstructs
the original application's model-4 boot-entry, file-size, and flash-block
dispatch through injected callbacks. It has no EFM adapter and is not called
by the trial app. `python firmware/test_update_protocol.py` executes the
compiled dispatcher against synthetic flash and compares its acknowledgement
frames with the original Thumb routine at `0x1D194`.
`python recovered/compare_update_dispatch.py` also executes the original
boot-entry branch: it writes preference ID 1 with byte `0x11`, restarts only
when that save succeeds, and sends an `N` acknowledgement on failure. The
reconstructed preference store now accepts ID 1 and its full-log rollover.
The current offline build handles the original command-2 request, checks for
plausible address-zero boot vectors, writes ID 1 = `0x11`, then requests a
system reset. A failed save returns an `N` frame. It still does not handle
application flash-block writes. `python firmware/test_app_boot_command.py`
checks the compiled USB route and `python firmware/test_boot_entry_link.py`
checks its vector and reset gates. Bootloader entry remains untested on a
device, and the installed older prototype does not have this handler.
Settings now includes Update Mode after About. Confirm invokes the same
bootloader vector and preference gate; Cancel and Back leave the device in the
application. The screen reports "Boot unavailable" if the gate fails.

The last Type-C, HDMI, and Lightning scan is cached in RAM. Lifting the probe
and switching pages keeps the measured values on redraw. A fresh scan replaces
them; restarting the device clears them. `python firmware/test_retained_scan.py`
checks repeated Type-C redraws without compounding the stock 10 mV display bias.
The experimental fast timing profile halves the scan wait budget from 2400 to
1200 ms for Type-C and 850 to 425 ms for Lightning. The activity detector's
wait budget drops from 210 to 126 ms. GPIO and ADC order and sample counts
remain unchanged. These timings need comparison with the same physical ports
before relying on the readings. Build with `-StockScanTiming` on
`firmware/link_prototype.ps1` to restore the stock-derived waits.

The added USB Monitor follows Supply Monitor in the rotary page order. It
uses the existing monitor path to show VBUS, current, power, CC1, CC2, D+,
and D− DC voltages. An observed transition from about 5 V to above 5.5 V is
labeled as a VBUS step; it is not a USB-PD decode or a communication pass/fail
result. When VBUS falls below 0.5 V, the page holds the last powered sample
and marks it disconnected until a new powered connection. The display states
"DC only / no packet decode." `python firmware/test_usb_monitor.py` checks
the compiled hold and step state. Live voltage calibration and safe routing
still need hardware verification. The two monitor pages can be switched while
powered because they use the same path; turns toward connector scanning or
Settings still show the stock remove-cable warning.
`python recovered/compare_usb_identity.py` executes the original dispatcher
and rebuilt encoders with the same synthetic chip ID. Their 92-byte identity
and two-byte ping payloads, plus the ping counter transition, match for three
request arguments each. The rebuilt frame headers and XORs are checked as
well. The connected original device also returned `OY` to a non-flash ping on
COM18 using `python -m protocol.query_ping COM18`. After the hardware trial,
the rebuilt handler returned `OY` on that port.

Run `powershell.exe -NoProfile -ExecutionPolicy Bypass -File firmware\build.ps1`
from the repository root to compile the module with Arm GCC. This produces
object files. The build also compiles the
[HDSC system module](vendor/HDSC/Device/Source/system_hc32f460.c) against
the HC32F460 register header and Arm CMSIS core header. These vendor files
come from HDSC device pack 1.0.11 and Arm CMSIS 5.9.0; their licenses and
provenance are in [vendor/README.md](vendor/README.md).

The build also compiles the official HDSC core, 16 driver modules, eight USB
device core, CDC class, and descriptor objects, plus the reconstructed USB
board and CDC application objects. The driver symbol matches are
recorded in [vendor_symbol_map.tsv](../recovered/vendor_symbol_map.tsv).
The USB FIFO configuration in [`usb_app_conf.h`](include/usb_app_conf.h) is
the vendor CDC example's configuration; the original image uses the same CDC
endpoint numbers and 2048-byte TX ring. [`ycs_usb_bsp.c`](src/ycs_usb_bsp.c)
reconstructs the USB PLL, pins, and interrupt setup, while
[`ycs_usb_app.c`](src/ycs_usb_app.c) replaces the vendor UART bridge with
Tail-specific receive and transmit rings. The USB code is still untested on
the device. `python firmware/test_usb_descriptor.py` compares the linked
device, language, and CDC configuration descriptors byte for byte with the original's decompressed
runtime RAM. `python firmware/test_usb_transmit.py` executes the compiled
producer and vendor IN callbacks offline, checking a 100-byte reply split
into 63- and 37-byte packets and the ring wrap boundary.
`python recovered/compare_usb_bsp.py` executes both USB board setup paths
offline. The PLL configuration, USB clock source, PA11/PA12 and PA9 GPIO
settings, USBFS gate, interrupt source 275, IRQ 30, and NVIC writes match.
The original and bundled vendor builds pack the IRQ registration structure
differently, so the check compares the fields consumed by each linked driver.

[`ycs_buttons.c`](src/ycs_buttons.c) reconstructs the rotary control's
press and two direction events from the application. The pin assignments
and confidence levels are recorded in the [hardware map](../hardware/pinmap.md).
The prototype main loop polls these events continuously, as does the original
`app_main_loop` at `0x1D744`; there is no extra idle sleep that could hide a
short encoder pulse. `python recovered/compare_button_poll.py` runs original
`0x15774` and the linked replacement against the same synthetic pin waves.
Their GPIO reads, 10 ms delays, and events match for idle, bounce, short and
long presses, plus the shared long-hold latch. In particular, both sample a
pin a third time before counting its first held interval.

[`ycs_lcd.c`](src/ycs_lcd.c) reconstructs the panel reset and command stream,
RGB565 pixel writes, rotation, fill, original bitmap font drawing, and RGB565
image blits. [`extract_fonts.py`](extract_fonts.py) extracts the six font
tables and four settings icons byte-for-byte from the supplied image into
[`ycs_fonts.inc`](src/ycs_fonts.inc) and
[`ycs_settings_icons.inc`](src/ycs_settings_icons.inc). It also writes the
Supply Monitor icon, both connector diagrams, and the original About logo in
[`ycs_about_art.inc`](src/ycs_about_art.inc). The source image SHA256 is
checked before extraction. It also writes the original GBK menu labels to
[`ycs_menu_text.inc`](src/ycs_menu_text.inc). Run
`python firmware/verify_menu_glyphs.py` to check that all extracted Chinese
characters exist in the recovered font tables. [`ycs_settings.c`](src/ycs_settings.c)
draws the settings screen with the recovered row positions, colors, icons,
fonts, and both language choices. Menu row fills now follow the recovered
`x=35..204` region, while the inclusive selected outline and side triangles
follow `0x1AA88` and `0x15EDA`. The selected Back outline and its smaller
triangles follow the `0x1A948` state handler. The Back label starts at x=100,
matching the original Settings draw routine. Run
`python recovered/compare_settings_layout.py` after linking to compare the
original and rebuilt row rectangles, icon positions, and text positions,
including centered titles and every saved-choice dot pixel, as executed Thumb
code across seven menu pages in both languages. The original title-centering
and radius-five circle helpers run during this check.
`python recovered/compare_splash_layout.py` also compares the first splash
screen's rotation, clear rectangle, image hash and placement, and all four
centered text lines against original `0x18D00`. It separately compares the
About screen's clear, logo, and four text lines against original `0x19DE0`.
The About version now comes from the post-migration preference read in the
write-enabled image; the normal read-only image initializes its display text
to the compiled version. The comparison checks a second synthetic version to
confirm that the original and rebuilt renderers both use the supplied value.
The About check excludes the battery icon, which the original refreshes on
its timer rather than inside `0x19DE0`.
The shutdown
menu's Never label uses a five-pixel-higher baseline than its numeric choices;
the Chinese Back label is centered at x=104/y=256 while the English label
starts at x=100/y=254. The row color `0x1107` is also the original value; its
appearance in a camera photo is brighter than a direct RGB565 preview.
Saved choices use the original
radius-five circle routine at `0x15E40`, centered at x=198. The panel
command/data table is
checked against the decompiled original with
`python recovered/verify_lcd_sequence.py`. Run
`python firmware/test_lcd_init.py` to execute the compiled panel initializer
with SPI and GPIO calls intercepted, checking reset, command bytes, delays,
screen clear, and display-on order. Call
[`ycs_lcd_bus_init()`](src/ycs_lcd_bus.c) first to configure SPI3. The original
also configures but disables DMA1 channel 0; its fixed RAM source address and
SPI1 trigger are reproduced for analysis. The supplied application's only
`DMA_Cmd` call disables this channel, so the reconstruction leaves it disabled.
The display controller part number is not yet identified. The replacement
firmware has started on the board, but the physical display is not yet checked.
Run `python firmware/render_settings_emulated.py all` after linking the
prototype to render all eight photographed Settings and submenu pages from
compiled Thumb code. The contact sheet is `build/menu-emulated-contact.png`.
Run `python firmware/render_settings_emulated.py main` for the compiled
Type-C, HDMI, Lightning, and loaded Supply Monitor screens in
`build/main-emulated-contact.png`. The latter uses the photographed sample
(`4.951 V`, `0.172 A`, `0.855 W`) and corresponding ADC values. The emulator
intercepts LCD drawing primitives and supplies a synthetic full battery
sample; it does not exercise the panel or physical rotary control. The
Lightning preview rotates the finished image 180 degrees as an approximation
of the hardware display transform.
Run `python firmware/render_settings_emulated.py hdmi` for the added HDMI
pin page in `build/hdmi-emulated.png`. Its readings are synthetic and test only
the compiled renderer.

[`ycs_monitor.c`](src/ycs_monitor.c) draws the Supply Monitor background,
three colored measurement rows, labels, and numeric values. The row positions,
colors, and inclusive lower field outlines come from the original
`draw_supply_monitor` at `0x1905C`. The photo remains the visual reference for
the lower icon and status area until device display testing.
The monitor title now follows the language choice: the Chinese title uses the
original `Power供电监控` GBK bytes and x=48, while English uses `Supply Monitor`
at x=44. Run `python recovered/compare_monitor_layout.py` after linking to
compare the executed original and rebuilt screen clears, colored bands,
outlines, labels, glyph locations, and zero-value readout positions in both
languages. It executes the original floating-point instructions and substitutes
a fixed zero string at its formatter call. The comparison now traces each
base renderer alone, including text call order, since the original writes
`0.000` in all three large fields immediately on page entry.
The prototype waits for the 51-tick monitor gate before its first
power-monitor sample and ADC reads of channels 12, 11, 10, and 13 for D+, D−,
CC1, and CC2; the application uses `3.3 / 4096` volts per ADC count. It reads
the on-chip OTS at that gate with the original `737272.75` slope and `27.55`
offset. The integration loop refreshes the primary and
auxiliary display values after 51 TMRA1 ticks and sends cached USB telemetry
after 10 ticks, matching the original `0x13404` and `0x17AFC` counters. On the
recovered clock configuration, these are about 0.5 and 0.1 seconds.
The live primary renderer now follows original routine `0x112AC`: it formats
float32 voltage, current, and power with three-decimal rounding and the
original five-character display limit. It handles a zero bus reading, the
36 V voltage warning, and the 6.8 A current warning. The original resets
cached current and power when bus voltage is zero, and resets current when
it exceeds 6.8 A while bus voltage is at most 3 V. Run
`python recovered/compare_monitor_primary.py` to compare executed original
and rebuilt text, warning draws, beeps, and cached values for 248 fixed,
boundary, and seeded operating-range samples.
The isolated original formatter lacks its locale decimal separator; this
check restores that separator before comparing its emitted digits.
The OTS temperature is polled on each monitor refresh, following the
`0x13404` to `0x16E64` call path.

[`ycs_temperature.c`](src/ycs_temperature.c) reproduces the OTS setup at
`0x16ABA` and the `10000`-poll read at `0x133E4`. The original draws its
temperature as an integer; the prototype uses the extracted original
thermometer and degree-Celsius glyphs.
`python recovered/compare_temperature_setup.py` executes the original and
rebuilt setup and read wrappers. It compares the exact 12-byte OTS
configuration, clock gate, successful readings, timeout value, and five
register-level conversions. The original enables auto-off bit 3; the rebuilt
configuration now matches it.

[`ycs_battery.c`](src/ycs_battery.c) reproduces the meter geometry and ADC5
thresholds at `0x18958`, including the four charging animation bars. It now
also reproduces the original low-battery warning at ADC5 below `0x8F5` and
the shutdown request at or below `0x8CA` while charging is inactive. A failed
ADC conversion is kept separate from an actual low sample. Each timed battery
refresh now uses one ADC5 reading and one PA9 reading for both the displayed
meter and the warning/shutdown decision, as the original `0x18958` does.
The four original
GBK warning glyphs are extracted from the image; hardware polarity and ADC
calibration remain unverified. [`preview_display.py`](preview_display.py) renders the screen
from the original bitmap data for an offline visual check; it does not execute
the MCU build.
`python recovered/compare_battery_indicator.py` executes the original and
rebuilt drawing paths, comparing every painted indicator pixel at ten ADC
threshold samples and through six charging animation frames. It captures the
original outline's omitted lower-right endpoint and the fifth-frame clear.
`python firmware/test_battery_safety.py` executes the compiled decision path
at the exact ADC boundaries, including a timeout, warning rearm, charging
suspension, and settings-page behavior. It also checks that the compiled
power startup holds PB1 high and that shutdown sounds 500 pulses before
driving PB1 low. These GPIO actions have not been tested on the board.

[`ycs_menu.c`](src/ycs_menu.c) connects the rotary events to the photographed
Settings → Display, Language, Reset, and About screens, including the
ShutdownTime, ScreenRotation, and DefaultHome choices. The labels and saved
selection markers come from the [screen photographs](../hardware/screens/README.md).
After linking the prototype, `python firmware/test_menu_navigation.py` runs
the compiled Thumb menu handler offline through the main screens, Settings,
submenus, Reset, Back, and both saved and inert home choices.
The About handler at `0x17FB4` returns to Settings on a short press or either
rotary direction; the offline navigation check covers all three events.
`python recovered/compare_menu_events.py` executes the original and rebuilt
Thumb event handlers from all 33 menu states with press and both rotary
events. All 99 next states, saved settings, and proposed preference writes
match. The original Reset dialog crosses into Language on a boundary turn:
backward from Confirm selects Language Back, and forward from Reset Back
selects Simplified Chinese. The rebuild preserves these transitions.
The startup sequence now initializes the LCD, controls, ADC, timer, USB,
temperature sensor, I²C monitor, and signal select before loading menu
preferences. It then starts the timer, shows the splash, draws the saved home
page, sounds the startup tone, then enables ADC averaging and the detection
inputs before a 50 ms settling delay and the first measurement. This follows
the separate `0xFBC4` and `0xF9FC` calls in original entry `0x1D744` and
avoids drawing monitor auxiliary readings before channels 10 and 13 are
configured. Detection setup receives the saved home state, so Supply Monitor
startup does not apply the connector-mode input pullups.
`python firmware/test_app_startup_order.py`
checks this compiled call order with peripherals intercepted. The original
application entry at `0x1D744` is the reference for the major ordering points.
The original also explicitly enables interrupts after signal-path setup;
the prototype now does so before loading preferences, allowing timer and USB
interrupts even if the bootloader left PRIMASK set.
Its startup splash follows `draw_splash_screen` at `0x18D00`: the original
111×106 logo at `(65,30)`, the GBK product name from `0x18D88`, the two
English taglines, and `V1.0`. The prototype shows it briefly before the saved
home page and startup tone.
The About renderer at `0x19DE0` supplies the 111×106 RGB565 logo at `(65,30)`,
the original GBK company name, and the two English lines centered at y=160,
180, and 200. The original formats integer `101043` at flash `0x1D374` as
seven digits, stores it as preference ID 0 when needed, then draws the stored
value from RAM. The prototype uses one compile-time version constant for the
About page and read-only USB identity reply; it does not update preference
flash.
[`ycs_prefs.c`](src/ycs_prefs.c) reads one-byte settings from the original
two-sector flash log at `0xA000`/`0xC000` according to `0x131BA` and `0x128C0`.
It accepts IDs 5–9, applies the original `Q` initialization marker rule, and
never programs flash in the normal build. This reader still needs comparison
with a full device flash backup.
`python recovered/compare_menu_preferences.py` executes the original menu
loader and linked replacement with five simulated preference sets. The
effective startup choices and proposed writes match, including the missing
marker case and the original zero-to-Type-C home fallback. This does not
establish the live preference values. Menu changes are held in RAM while
`YCS_ALLOW_PREF_FLASH_WRITES` stays at its default of zero. The menu now calls
the gated save API for changed choices, the initial `Q` marker, and Factory
Reset in the recovered order. The separate [`ycs_prefs_log.c`](src/ycs_prefs_log.c)
encodes and plans one-byte records; [`ycs_prefs_store.c`](src/ycs_prefs_store.c)
commits them through an injected word-program callback, and
[`ycs_prefs_flash.c`](src/ycs_prefs_flash.c) provides an EFM adapter behind
the build gate. `python firmware/test_prefs_log.py` runs the ARM code in a
Thumb emulator against simulated flash, including a torn record header and
interrupted cleanup of older records. It also checks that a matching value
in a retired sector is moved before that sector can be erased. The new
rollover copies complete active records for all IDs and rejects ambiguous
sector states before erasing. The seven-byte ID 0 version record has an
offline-tested commit and rollover path (`python firmware/test_prefs_version_store.py`).
The separately built write-enabled trial now invokes this path during
startup at the original post-splash point; the normal build omits it. After
building both images,
`python firmware/test_version_startup_link.py` checks the linked call order
and confirms that the normal image includes the USB boot-flag writer while
omitting the menu version migration. The enabled reader
follows the active sector;
run `./firmware/link_prototype.ps1 -AllowPrefFlashWrites` followed by
`python firmware/test_prefs_rollover_reader.py` for its offline check. The
write-enabled image is saved separately as `prototype_prefwrite.elf` and
`prototype_prefwrite.bin`; the default `prototype` image permits only the
USB boot-flag write, while menu preference writes remain disabled.
The original rollover drops menu settings IDs 5–9. See
[preference evidence](../hardware/preferences.md).
The original top-level Type-C →
Lightning → Supply Monitor → Settings
rotation and reverse direction come from the recovered event and draw tables
at SRAM `0x1FFF8064` and `0x1FFF8174`, plus handlers `0x1CFFC`, `0x1665C`,
and `0x170EC`. The prototype inserts HDMI between Type-C and Lightning. The
user reports scrolling through Type-C, HDMI, Lightning, and Settings on the
flashed unit. Startup dispatches to TailDetec or PowerDetec from saved
preference ID 7, following the original `0x18CB8` path.
The settings, display, shutdown, rotation, default home, language, and reset
menus now select original Simplified Chinese or English labels according to
preference ID 5. The About page retains its original bilingual branding.
The rotation choice now applies the original `0x156EC` policy: Settings remain
upright, Auto turns the Lightning home page 180 degrees, and manual 180 degrees
turns the three original home pages and the inserted HDMI page.
`python recovered/compare_lcd_rotation.py` executes original `0x15C90` /
`0x1589C` and the rebuilt LCD functions in Thumb emulation. Both rotations
produce identical command and data streams for four display windows, including
the 36-pixel Y offset in the 180-degree orientation.
The shutdown setting feeds the TMRA1 inactivity timer reconstructed in
[`ycs_timer.c`](src/ycs_timer.c). The power hold and tone routines in
[`ycs_power.c`](src/ycs_power.c) reproduce
the PB1 and PD2 calls at `0x170C0`, `0x107E4`, and `0x172BC`. See the
[shutdown evidence](../hardware/shutdown-timer.md). The timer ISR calls the
power-off routine at the original threshold. This has not been run on the board.
The original DefaultHome press handlers save TailDetec (state 1) and
PowerDetec (state 3). Their CurveDetec and MaticRecovery handlers do nothing
on press, so the prototype leaves those two rows inert too.

[`ycs_connectors.c`](src/ycs_connectors.c) contains static Type-C and Lightning
screen renderers. The connector bitmaps are extracted byte-for-byte from the
original image at `0x2C048` and `0x24280`, respectively. The original layout
functions at `0x1C1BC` and `0x18DE0` establish their display coordinates,
titles, and pin-label rows. The result renderers follow `0x1C314` and
`0x18F18`: they map the measured slots to contact rows, display `OL`, `GND`,
or three-decimal voltages, and apply the original green/red thresholds. The
offline Thumb comparison `python recovered/compare_connector_layout.py`
checks the executed base fills, diagram positions, exact label bytes, font
colors, and bottom navigation glyph for both connector pages. This caught
one-pixel panel overdraw, missing spaces around pin labels, and the original
bottom literal `NTXT` at x=104 (an apparent typo in the shipped firmware).
`python recovered/compare_connector_results.py` compares the original and
rebuilt Type-C and Lightning result dispatch: measured slots, row coordinates,
display rules, and fixed labels. It covers the original Type-C 10 mV bias
when four slots exceed 3 mV, the exact boundary, and a repeated draw that
applies the bias again to stored measurements.
The float comparison at the `0.1 V` boundary still needs a hardware comparison.
The Type-C signal rule at `0x15258` was checked in Thumb assembly and now
distinguishes red `GND` below 0.1 V from green numeric readings between 0.1
and 2.3 V. `python recovered/compare_connector_result_colors.py` executes
all four original classification routines and the rebuild at 11 representative
voltages to compare their labels and colors.
`python recovered/compare_connector_numeric.py` also runs the original
formatter and compiled renderer at eight values, including half-millivolt
cases; the rebuild now matches the original's three-decimal rounding.
The original transition overlay
and behavior on connector removal
are recorded in [connector result evidence](../hardware/connector-results.md).
The connector renderers are reached through the reconstructed top-level
navigation. The prototype now calls the detector in Type-C and
Lightning modes, scans on a connection change, and overlays these results.
`python firmware/test_app_connector_loop.py` executes three compiled main-loop
passes with one persistent Type-C connection and a short press. It confirms
one scan on connection, one on press, and no extra idle scan. The current
offline build also triggers a test when one active-page ADC input falls below
3000 counts, retaining the original full-connector classifier first.
The user reports that the display presents these pages and that pressing the
rotary control with a connector attached shows `Test` and then a reading.
With no connector attached, a press produces no visible test result. This
matches the prototype's connection-change scan gate; numerical accuracy and
pin routing still need device measurement. See the
[first device trial](../hardware/trial-2026-12-11.md).
`python firmware/test_connector_scan.py` runs the compiled driven scans in a
Thumb emulator with GPIO, ADC, and delay calls intercepted. It checks the
Type-C and Lightning phase order, sample-to-slot mapping, float conversion,
and the connector detection thresholds against `0x11870` and `0x1D454`.
`python recovered/compare_connector_detect.py` additionally runs original
`0x11870` and the rebuilt classifier against the same ADC input in 20 cases.
The classifications and complete GPIO, ADC, and delay call traces match,
including threshold boundaries and inactive menu states. The new single-pin
activity path is an extension and still needs physical validation.

[`ycs_hdmi.c`](src/ycs_hdmi.c) adds an HDMI page after Type-C in the
prototype's rotary navigation. A generated RGB565 HDMI Type-A socket image
sits between its pin readings, following the original Type-C page's diagram
layout. Its 233-pixel height matches the Type-C diagram. The socket is rotated
90 degrees to align odd pins on the left and
even pins on the right. Regenerate the artwork with
`python firmware/generate_hdmi_diagram.py`. The page labels pins 1–19 using
the Mozzwald adapter's silkscreen map and shows the existing Type-C scan in
volts or `OL`. [`ycs_result_thresholds.h`](include/ycs_result_thresholds.h)
shares the recovered Type-C voltage cutoffs with the HDMI renderer. HDMI uses
yellow for the intermediate `OL` branch; the original Type-C renderer uses
green there. `python firmware/test_hdmi_colors.py` checks the compiled color
choices. The colors are not a fault verdict.
Pressing the knob requests a new scan, while turning it advances to Lightning;
the page shows the same bottom next cue as Type-C. It makes no pass/fail
decision.
Pins 3, 8, 13, and 18 use the same reconstructed scan slot. The screen shows
the value for each mapped contact without a special marker; they are not
individually observable with the current scan.
`python firmware/test_hdmi_mapping.py` checks the compiled mapping in
Thumb emulation. The contact map, stimulus, and results still need physical
validation. See [HDMI evidence and limits](../hardware/hdmi-breakout.md).

[`ycs_connector_scan.c`](src/ycs_connector_scan.c) reconstructs connector
classification and the driven measurement sequence from `0x11870` and
`0x1D454`. Type-C sampling uses PA8, PB15, then PB14 with ADC6 and seven
multiplexer positions; Lightning uses PB14 with ADC7. The original conversion
is `raw × 3.3 / 4096 × 1000` millivolts. The Type-C slot-18 average also
subtracts a `0.2 mV` offset only when above that threshold, matching the
original soft-float branch. The three drive pins are initialized
as in `0x15118`. The prototype now calls this module; external
routing remains unverified.
`python recovered/compare_channel_select.py` executes original `0x1C708`
and `0x1D114` alongside the rebuilt channel and mode selectors in Thumb
emulation. Their GPIO call order and levels match for mux channels 0 through
8 and mode values 0 through 4, including the original invalid-mode PC12 pulse.

[`ycs_i2c_bus.c`](src/ycs_i2c_bus.c) reproduces PC6/PC7 I2C3 setup at
400 kbit/s from routine `0x166A4`. `python firmware/test_i2c_bus_init.py`
checks the compiled pin, clock, timing, and bus-wait calls against that routine.
The `0x40` power monitor's register protocol is recovered. In the shipped
application's direct call graph, the only callers of I²C transaction wrappers
`0x13DA0` and `0x13E20` are `0x145E4` and `0x14612`; both pass address
`0x40`. This does not rule out an indirect call or bootloader I²C use.

[`ycs_clock.c`](src/ycs_clock.c) reproduces the original 200 MHz main PLL and
bus timing sequence at `0x10490`. This routine matches the official DDL 3.2.0
evaluation board's `BSP_CLK_Init`, including PH0/PH1 crystal pins and flash,
SRAM, and GPIO wait cycles.

[`ycs_signal_select.c`](src/ycs_signal_select.c) reproduces PC13–PC15 channel
selection and PC10–PC12 mode selection from addresses `0x1C708` and
`0x1D114`. It now also initializes PB2, PC5, and PC9 low as `0x12AB2`
does, then drives all three low for the Type-C and Lightning pages and high
for Supply Monitor, matching `0x1C1BC`, `0x18DE0`, and `0x1905C`.
The connector initializer drives PB14, PA8, PB15, and PC12 high in the
original order, then the mode selector later configures PC10–PC12. Run
`python firmware/test_connector_init.py` to check these compiled GPIO call
sequences offline. The monitor refresh now calls the PC10–PC12 mode selector
before its I²C sample, as `0x13404` does. It alternates mode 0/1 unless the
original 6 V or 1 A hold flag is set; current at or below the binary double
`0.1` threshold clears both flags. `python firmware/test_monitor_mode.py`
checks the compiled transitions and float32 boundary behavior offline.
`python recovered/compare_monitor_mode.py` also executes original `0x13404`
and the rebuilt selector/hold functions with eight matching synthetic bus and
current readings. Their mode calls and all three state bytes agree, including
the `0.1` float32 boundary and held-mode recovery.
The original event dispatcher at `0x166FC` also blocks either rotary turn
while Supply Monitor reads above `0.5 V`. It draws the red “Please remove the
fast charging cable” warning at `0x17130`, waits two seconds, and redraws
Supply Monitor without changing pages. The prototype now follows that path;
`python firmware/test_monitor_exit_guard.py` checks the compiled guard against
the binary's branch and threshold. The warning uses the original GBK text,
whose six glyphs are present in the extracted 16-pixel font.
The external signal paths remain unconfirmed.

[`ycs_adc.c`](src/ycs_adc.c) reconstructs ADC1 channel setup, eight-sample
averaging, detection inputs, and the two-conversion read helper. The setup
clock masks are checked against the literal values in the supplied image.
`python recovered/compare_adc_read.py` executes original `0x130BC` and the
linked replacement for immediate, delayed, and timed-out conversions. Their
driver call streams, read counts, and results match, including the original's
single timeout counter shared across both conversion starts.
The four auxiliary ADC readings use the recovered `3.3 / 4096` scaling.
The original reads channels 10–13 in order only when VBUS exceeds 3 V,
then draws CC1, D−, D+, and CC2 in that order. A zero temperature leaves
its field blank. [`compare_monitor_aux.py`](../recovered/compare_monitor_aux.py)
executes the original and rebuilt routines for the photographed readings,
the 3 V boundary, and 256 raw ADC values. It preserves the original's
single-precision steps and two-decimal rounding, including the 0.825 V
and 2.475 V boundaries.
`python recovered/compare_temperature_setup.py` also executes original and
rebuilt OTS setup and read paths. Their configuration bytes, peripheral clock
gate, success and timeout results, and five register-derived temperature
values agree. The comparison resolves the rebuilt calibration variables from
ELF symbols so it remains valid when RAM layout changes.

[`ycs_power_monitor.c`](src/ycs_power_monitor.c) reconstructs the `0x40`
I²C power monitor's register transactions, calibration writes, and voltage,
current, and power scaling. Its
[hardware notes](../hardware/power-monitor.md) explain the INA226-compatible
register map and the scaling evidence. `python firmware/test_power_monitor_i2c.py`
checks the compiled initialization and sample transaction order, byte order,
and ACK restoration against the recovered routines.
`python recovered/compare_power_scaling.py` executes all three original
scaling routines and their linked replacements with identical synthetic
register values. The float32 outputs agree bit for bit for 19 values per
routine and another 301 consecutive current-register values.

## Offline linkage prototype

### YCS USB updater status

The installed 183,164-byte [`prototype-unverified.bin`](../artifacts/prototype-unverified.bin)
has valid application vectors for base `0xE000` and fits in 179 of the
updater's observed 1,024-byte blocks. The current offline `build/firmware/prototype.bin`
is a newer image with untested changes.
On 2026-12-11, the connected unit's bootloader acknowledged all 179 blocks
and restarted the replacement application. Its USB identity and ping passed
a live smoke test with the original chip ID and version. This verifies only
the update transfer and basic USB startup, not the other hardware functions.

The installed trial application's USB loop does not handle model 4/command 2,
which the YCS updater uses to enter the bootloader. The current source adds
that handler, but it cannot restore the installed image over its existing USB
connection. The bootloader below `0xE000` is
absent from the supplied `Tail-YCS.bin`, and there is no full-flash backup or
verified restore path for the connected device. Do not treat this hardware
trial as a validated release. Further deployment requires a full-flash backup
and restore check, a verified bootloader re-entry path, and physical board
validation.

Run `./firmware/link_prototype.ps1` to compile and link
[`prototype_main.c`](src/prototype_main.c) with the current modules. The
[startup](src/startup.S) and [linker script](linker.ld) reproduce the
application base, 160-word vector table, and initial stack pointer from the
supplied image. The resulting `build/firmware/prototype.elf` and `.bin` are
an experimental hardware trial: the entry function initializes the recovered
interfaces, draws the saved home page, samples the power monitor at about
2 Hz, refreshes displayed values at the same cadence, and polls buttons. It
also starts
USB CDC, responds to the original information query, and emits model 4,
command 5 telemetry when requested. It navigates the photographed Settings
submenus using RAM-only choices. Static analysis does not establish that the
reconstructed peripheral setup or transitions work on the physical board;
only USB startup has been checked on the device.
The main loop now follows original `0x1D744` call order: battery refresh,
connector detection and scan, monitor update, button polling, USB receive,
button dispatch, then telemetry. This preserves the priority of the original
blocking scan and low-battery warning paths; their timing still needs a board
test. `python firmware/test_app_loop_order.py` queues a valid USB ping, executes
a compiled loop pass with a knob press, and checks that the packet is parsed
and answered before event dispatch.
`python recovered/compare_monitor_telemetry.py` executes the original
`0x17AFC` conversion and the linked sender with the same cached measurements.
Their eight-byte payloads agree for six values, including the live capture
`4.948 V` and `0.174 A`; the linked sender's frame header and XOR are checked.
The original routine also resets its ten-tick counter while telemetry is
disabled or another page is active; its page, enable, and counter gates were
executed in that comparison. `python firmware/test_app_telemetry_loop.py`
feeds model 4/command 5 through the linked USB receive ring and parser, then
executes a main-loop pass. It checks the complete loaded-monitor frame and
confirms that disabling telemetry or leaving Supply Monitor suppresses it.

The linker explicitly assigns ELF load segments so the first flash segment
starts at `0xE000`, rather than letting ELF headers make it appear to start
at address zero. [`verify_image.py`](verify_image.py) runs after each offline
link and checks both ELF load addresses, every vector target, and byte-for-byte
agreement with the raw BIN. It also disassembles the linked image and rejects
statically resolved branches outside that image, so the trial cannot directly
call leftover original application code. The current prototype passes this
check; the verifier prints the checked branch count for each build. Indirect
branches and data-derived function pointers
are outside this static check. It also bounds every allocated writable
section below the original `0x1FFFE438` stack pointer, reserving at least
3 KiB; the verifier prints the current writable RAM end for each build.
The verifier prints the current image's end
address after every build. This only verifies packaging; it does not establish that
the firmware will operate correctly on the board.
`python firmware/test_startup_emulated.py` executes the linked Reset_Handler
and SystemInit through entry to `ycs_app_main` in a Thumb emulator. It checks
the SRAM enable writes, initialized data copy, BSS clearing, FPU access,
`VTOR=0xE000`, and the USB and timer IRQ vector slots. The board-specific
clock register calculation is stubbed in this check; peripheral startup and
the bootloader's jump behavior remain untested.

Run `./firmware/link_prototype.ps1 -UsbProbe` to link a separate offline
`usb_probe.elf`. This pulls in the complete USB CDC stack, board hooks, and
clock setup, parses serial frames, and constructs the information reply. Its
menus and measurement logic are incomplete. It is likewise **not ready to
install**.

## Remaining device gates

The supplied binary starts at `0xE000`, so it does not contain the bootloader
or the live preference sectors. A full flash readback and a verified restore
path are required before replacing the application. The existing USB command
set has no flash-read command; [SWD backup steps](../hardware/debug-and-recovery.md)
are prepared but require a debug adapter and a continuity check of the board
pads. The manufacturer's UART ISP utility also supports whole-flash HEX
uploads for HC32F460xExx, but it needs an external USB-to-TTL adapter and a
verified connection to the MCU's programming and mode pins. The backup
validator accepts two complete ISP HEX uploads as well as raw SWD dumps. Once
two reads are validated, [`stage_trial.py`](../hardware/stage_trial.py) prepares
an application-only sector image and a matching restore image offline; it does
not flash the device. [`install_trial_swd.py`](../hardware/install_trial_swd.py)
revalidates the backup, staged files, and live flash before any sector write,
and verifies the complete flash afterward. Its default run is offline-only.
The reconstructed USB, LCD, connector scan, power, and button paths
still need controlled device tests. The new preference rollover has only
simulated power-interruption coverage. The SWD restore path can recover changed
preference sectors from validated full-flash backups before restoring the app.
Flash writes remain gated off in the default image. No replacement image has
been installed.
