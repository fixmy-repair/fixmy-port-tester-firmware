# USBFIX V0.4.6 application architecture

This is an evidence map for reconstructing the second-generation application.
Addresses refer to the supplied app payload linked at flash `0x5000`. The
resident bootloader is outside that payload and has not been read.

## Startup and memory

- The app vector table begins at `0x5000`; initial SP is `0x2001C3F0` and
  reset handler is `0x5294` (Thumb vector `0x5295`).
- Stock reset jumps through the data-initialization table and enters the
  application main routine at `0xF6B4`. That routine configures the clock at
  `0xC700`, sets up power-control GPIO, initializes TIMER4 and the seven
  scheduled tasks, waits for a stable power-button state, then repeatedly
  dispatches the scheduler at `0xFD1C`. The offline standalone `gen2_main`
  now connects clock, scan, key, display, and update modules; its physical
  startup behavior is still unverified. Its reset handler also enables
  CP10/CP11 FPU access before entering hard-float C code.
- The early main GPIO path configures PA0 as an input (`PCR=0x44`), PB1 as an
  output (`PCR=0x66`) and sets it, configures PB10 as an input (`PCR=0x44`),
  then resets PB1 and sets PB2. Task setup later configures PB2 as an output
  and sets it again. `inspect_power.py` traces these stock writes, and
  `../firmware/board_gpio.c` matches the resulting registers in emulation.
  The stock shutdown entry sets PB1 and resets PB2, likely releasing the
  board's power latch; the physical board-net roles still need confirmation.
- IRQ0 uses vector index 16 (`0x7239`) and dispatches via a RAM callback
  table; TIMER4 registers its tick handler there. IRQ1 uses vector index 17
  for the stock USART route. The standalone scaffold places direct handlers
  at those indices and sets VTOR to its own table at `0x5000` during reset.
- The startup initialization table at `0x152A8` has two records. The first
  expands compressed data from flash `0x152C8` into RAM `0x1FFF8000` for
  `0x520` bytes using code at `0x59EE`. The second initializes
  `0x1FFF8520–0x2001C3EF` using code at `0xDAEA`. Its source address
  `0x15364` is exactly the end of the stock payload. The initial SP is the
  next address. An extension must not assume free global RAM.
- The app image ends at `0x15363`, leaving flash space before OTA staging
  begins at `0x28000`. The offline diagnostic links into that space at
  `0x15400`, with only flash-resident code and strings.
- Embedded source paths name `hc32f46x` ADC, clock, GPIO, SPI, USART, flash,
  and timer drivers. The exact chip variant and board wiring are still
  unconfirmed.

## Measurement and display

- `scan_next_type_c_position` at `0x10B60` cycles through 20 GPIO selector
  states. `store_type_c_measurement` at `0x110C4` stores one processed ADC
  value per state. The [scan map](scan-map.md) records every resulting display
  slot and label. The reconstructed `../firmware/scan_gpio.c` drives the six
  selector lines; its register-write sequence matches stock in emulation.
- Five cycles of all 20 positions are collected before
  `finalize_type_c_samples` at `0x10294` averages and classifies each slot.
  The stock app has separate Type-C and Lightning result arrays and uses some
  of the same scan states for Lightning.
- The measurement service at `0x5FB8` copies six ADC counts into RAM and
  converts them to volts with a `3.305/4096` scale. Its channel setup mask is
  `0xFC`; [scan-map.md](scan-map.md) records the observed downstream use of
  each float. The reconstructed `../firmware/scan_adc.c` initializes the six
  channels and captures and scales their counts; its synthetic readings match
  the stock measurement service in emulation. The board-level analog
  circuitry remains unverified.
- `show_page` at `0xE8C0` selects stock page IDs 0–4. It calls the stock
  Type-C renderer at `0xAB6C` and Lightning renderer at `0xA32C`. The Type-C
  page draws a 240×284 canvas with two ten-result banks.
  Page 1 invokes the summary at `0xA56C`; task 5 checks the page-state byte at
  `0x1FFF84B4` to toggle between the summary and the last result on a long
  press. Stock task startup shows welcome page 0, delays, then shows summary
  page 1. The standalone app now implements a local summary and wires that
  state check into its Type-C and Lightning flow. The stock summary contact
  strings are stored at `0x150E4`: seven Lightning names followed by two
  ten-contact Type-C banks. Stock helpers `0xE428` and `0xE3C0` place normal
  labels in a five-column grid and abnormal labels in a seven-column grid.
  The reconstructed grid, including stock contact text, matches the stock
  renderer in Thumb emulation for mixed Type-C and Lightning results. Frame
  art remains local.
  The stock LCD initializer at `0x9B0C` resets the panel, sends command/data
  bytes through SPI, and chooses one of four rotation values. The recovered
  `../firmware/lcd_init.c` matches all 138 callback events for each rotation
  under emulation; the physical SPI driver and display-pin paths remain to be
  integrated and checked on hardware.
  The stock byte writer waits on SPI3 status bit 5 at `0x40020014`, then
  writes the byte to `0x40020000`. PB8 distinguishes a command from data,
  and PB5 brackets each single-byte transfer. PB9 is used in the reset
  sequence and PF2 during panel setup. The reconstructed
  `../firmware/lcd_transport.c` matches those byte/control paths in emulation
  and bounds the ready wait. `../firmware/lcd_spi_startup.c` reconstructs the
  67 SPI3 startup register writes, including PB6/PB7 and a peripheral/DMA
  path, with exact trace matches under emulation for three starting register
  states. `gen2_board_gpio_lcd()` also reproduces the final PB9, PF2, PB8,
  and PB5 pin configurations. Neither setup is yet called by a standalone
  application or tested on the physical board.
  `../firmware/lcd_draw.c` now matches stock's address window and RGB565
  solid-fill byte stream for small rectangles in all four rotations. It uses
  a 64-byte chunk buffer instead of stock's full-screen scratch allocation.
  `../firmware/lcd_hardware.c` connects the recovered startup and transport
  pieces into one LCD initialization call, including PF2 control. This path
  links but remains untested on the physical tester.
  The ASCII glyph tables at `0x11695`, `0x11B09`, `0x120F9`, and `0x132C9`
  are contiguous and encode 6x12, 8x16, 12x24, and 16x32 characters in
  low-bit-first row order. `../firmware/extract_fonts.py` regenerates a
  checked local asset. `../firmware/lcd_text.c` matches stock opaque glyph
  colors and transparent pixel positions in Thumb emulation. Its diode-value
  formatter matches stock numeric characters and positions for sampled
  values from 0.394 to 2.707 V.
  Emulating the stock startup decompressor resolves the Type-C page's
  connector bitmap pointer to `0x6D480` and its two status icons to
  `0x70DD0` and `0x70F38`. Those addresses are beyond the supplied updater
  image, so their bytes are unavailable from that BIN. The standalone
  `../firmware/type_c_page.c` reproduces the 20 slot labels, row ordering,
  and numeric/OL/GND display rules using its own connector and mark shapes.
  Its row output was compared with stock Thumb execution, but it has not
  been shown on the board.
  The same stock scan stores ADC channel 7 readings into seven Lightning
  slots at positions 13–19, in slot order 5, 4, 3, 2, 1, 0, 6. The
  standalone scan model and scheduler now retain those values. The
  reconstructed Lightning finalizer matches the stock result states and
  restarts an unstable five-sweep set. The Lightning result page's stock
  bitmap points to `0x7111C`, outside the updater image; the local renderer
  uses drawn shapes while matching labels, value positions, and colors.
  `../firmware/hdmi_page.c` adds a standalone S01–S20 scan diagnostic and a
  connector-oriented HDMI page. The latter uses the user's reported contact
  positions for pins 1–8 and 11–19 with the breakout logo facing the display.
  Pins 9 and 10 remain unmapped because neither produced a confirmed scan
  contact. The complete
  physical map and pass/fail limits still need hardware measurements.
- The app has three key event callbacks at `0xEAE0`, `0xEB78`, and `0xEC20`.
  Stock button 2 tap starts a Type-C test, and button 3 tap starts a Lightning
  test. Stock button 1 tap logs an event; its long-press sets a flag.
  The reconstructed `../firmware/key_actions.c` matches all twelve
  key/event callback combinations in emulation. `../firmware/test_flow.c`
  matches fifteen manual-test and result transitions from task 5 at `0xFD68`.
  It still needs a caller to execute display, scan, and power actions.
  The key records at RAM `0x1FFF84CC` are three 14-byte state machines for
  active-low PA0, PA1, and PB0 inputs. The TIMER4 IRQ calls the stock key tick
  routine at `0xEDB0`; task 2 consumes events at `0xED18`. The reconstructed
  `../firmware/keys.c` matches stock initialization, GPIO register setup, and
  the nine debounce states under side-by-side emulation. Its combined timer
  service matches one stock IRQ with a pressed key; the higher-level button
  callbacks still need replacement UI integration.
- The startup decompressor initializes a scheduler pointer table at RAM
  `0x1FFF8098` with seven 20-byte task records. The main loop at `0xFD1C`
  invokes each enabled record's callback at offset `+0x10` when its period
  at `+8` elapses. The [scheduler inspector](inspect_scheduler.py) executes
  the stock decompressor and verifies all 14 init/poll callback addresses.

  | Task | Period (scheduler ticks) | Poll callback | Observed role |
  | ---: | ---: | ---: | --- |
  | 0 | 2 | `0x10154` | empty poll; initialization configures peripheral |
  | 1 | 500 | `0xFB70` | empty poll; initialization configures peripheral |
  | 2 | 500 | `0xFD08` | dispatches three debounced key events |
  | 3 | 10 | `0xF9D0` | calls the measurement service |
  | 4 | 50 | `0x10244` | advances the 20-position selector |
  | 5 | 10 | `0xFD68` | insertion, test, and result state machine |
  | 6 | 500 | `0xF9E8` | battery and power state polling |

  The tick duration is not independently measured. Task 5's state machine
  tests whether any Type-C or Lightning result is below 3.0 V, compares that
  inserted state with the previous one, and starts the corresponding test on
  a new insertion. Button 2 tap sets the same Type-C start flag, so it can
  start a test without an insertion transition. Completed five-sample scans
  move the state machine to the result page. These callbacks were absent from
  the first decompilation because their only references were in compressed
  startup data; marking them before Ghidra analysis raised the recovered
  function count from 352 to 367.
  The reconstructed `../firmware/presence.c` matches the stock seven-slot
  Lightning and twenty-slot Type-C insertion checks in emulation. It also
  matches the stock edge handler's Type-C priority when both inputs change
  together; the Lightning edge is processed on the next poll.
- TIMER4 at `0x40017000` supplies the scheduler counter. The stock setup at
  `0x10044` enables its peripheral clock, sets period register `+0x42` to
  `0x2904`, routes interrupt source `0x146` to IRQ0 at `0x4005105C`, then
  enables IRQ0. The handler at `0x10130` clears the timer flag, runs key
  debounce, and increments RAM counter `0x1FFF8008`. The offline trace script
  `inspect_timer.py` records these writes. The reconstructed
  `../firmware/timer4_tick.c` matches the stock register end state and IRQ
  acknowledgement in emulation and provides a combined key-and-tick path.
- The clock setup at `0xC700` produces the PLL, bus divider, flash wait, and
  source-select register state summarized in [clock-map.md](clock-map.md).
  The reconstructed clock driver matches the stock register end state in
  emulation and bounds oscillator/PLL readiness waits. Actual clock rates on
  this board remain unmeasured.
- The page-state byte is at RAM `0x1FFF84B4`. The offline HDMI diagnostic
  uses its two high bits to retain the classified or raw-average view across
  stock Type-C testing; the safety of that reuse still needs device testing.

## Serial updater and boot handoff

- The app's UART parser at `0x10678` accepts `E1` communication tests and
  `F0`–`F5` update commands. It also forwards `FA`, but the application
  dispatcher has no `FA` case. No flash-read command is visible in this
  application parser; the resident bootloader's serial interface remains
  unknown. `F0` erases staging sectors at
  `0x28000–0x4BFFF`. `F2` accepts a descriptor whose image size is at most
  `0x24000`. `F3` stages numbered data packets, and `F4` writes the final
  data packet and compares a byte sum of the staged payload with the
  descriptor. `F5` writes an eight-byte record at `0x7F000` if the final
  packet routine set its ready flag, then resets. The ready flag is set
  before the `F4` checksum comparison, so an `F4` error ACK alone does not
  prove that a subsequent `F5` is harmless. The bootloader may perform its
  own validation, but that code is unavailable.
- The [UART map](uart-map.md) identifies USART3, PB12/PB13, the receive
  callback and interrupt source, 1 Mbaud, and the AIRCR reset request after
  an F5 ACK. The reconstructed `../firmware/usart3_link.c` sends complete
  replies and defers reset until transmission completes. The separate
  `../firmware/usart3_startup.c` configures USART3 registers from an explicit
  PCLK1 frequency and routes its source to IRQ1. The clock tree, IRQ1 vector,
  and physical UART behavior remain unverified.
- The eight-byte boot record is assembled in RAM at `0x1FFF8510`. The app
  writes magic `0x5A` at byte 0, a staged-image CRC16 at bytes 1–2, and the
  image size at bytes 3–6. The meaning of byte 7 and the bootloader's checks
  remain unknown. Emulating the stock startup decompressor shows all eight
  record bytes begin at zero, so byte 7 remains zero in the observed
  application path. The call sequence at `0x114EA–0x114F6` passes only the low 16 bits of the
  image length to the CRC16 routine, even though the stock image is longer
  than 65,535 bytes. The descriptor size and byte-sum comparison use the full
  32-bit length. This CRC16 is separate from the 32-bit descriptor checksum
  computed by the Windows updater. Unicorn execution of the stock CRC routine
  over staged stock and diagnostic payloads matched the reconstructed
  algorithm: `0x9DE5` for stock (868 bytes processed) and `0xD5FC` for the
  current diagnostic (1,551 bytes processed). This validates the application
  calculation, not the unread bootloader's acceptance of either image.
- The portable `../firmware/ota_model.c` reproduces the packet and staged
  CRC16 routines and UART packet acceptance in side-by-side Unicorn checks.
  Its boot-record preparation
  requires matching staged and descriptor sizes and byte checksum before it
  emits a record. This is stricter than the stock `F4` ready-flag timing and
  has not been integrated into a runnable replacement application.
- The transport-neutral `../firmware/ota_session.c` models `F0`–`F5` actions
  in two phases. A complete stock updater packet plan is accepted in emulator
  tests, and eight no-flash ACK/error cases match the stock dispatcher.
  `../firmware/ota_runtime.c` now composes this session with packet parsing,
  flash staging, checksum, boot-record preparation, and six-byte ACKs. A
  complete small-image transfer, full 66,404-byte stock-image transfer, and
  failed-write rejection run in Thumb emulation. The USART3 register transport is implemented separately and
  target-linked with the runtime. UART peripheral register setup is also
  target-linked, but clock-tree setup, an IRQ1 vector, physical reset timing,
  and bootloader validation remain unimplemented.
- The `../firmware/ota_flash_plan.c` source buffers 8 KiB blocks, limits
  staging erases to 18 sectors at `0x28000–0x4BFFF`, and writes the eight-byte
  boot record only at `0x7F000`. An emulator-only integration check runs the
  entire stock image through packet decisions, staged flash callbacks, byte
  sum, and boot-record preparation. This validates address planning and data
  assembly, not physical EFM programming or bootloader acceptance.
  The direct EFM driver restricts all erase/program addresses to staging or
  the eight-byte boot record. It now saves and restores `PRIMASK` around each
  transaction, matching the stock application's interrupt-masked flash-write
  wrapper. The critical-section path has only been tested through emulated
  callbacks, not on the tester.
- The vendor updater BIN contains the app payload followed by a 16-byte
  descriptor. The [protocol code](../protocol/ota_protocol.py) reproduces its
  checksums and packet framing. The [dry-run packet plan](../protocol/ota_plan.py)
  reproduces the updater's F0/F1/F2/F3/F4/F5 sequence. `F0` is excluded from
  the stand-alone probe CLI because it erases staging immediately.
- The supplied Windows updater's QML file chooser selects an external `*.bin`
  file, and `config.json` starts with an empty BIN path. An inventory of its
  1,743 PyInstaller archive entries found no resource named as a firmware
  image. Its extracted OTA-handler bytecode has 105 string/bytes literals;
  the largest is 34 bytes. The [inventory script](inventory_updater.py)
  reproduces these checks. This provides no bootloader recovery image and
  does not exclude an unnamed or encoded resource elsewhere in the EXE.
- The [updater entry inspection](inspect_updater_entry.py) walks every nested
  code object in the packaged `main`, `Uart_Handlers`, `Ota_Handlers`, and
  `ConfigJson` modules. The UART handler opens a `QSerialPort`, configures
  8N1 baud, clears it, and reads/writes bytes; OTA start sends `F0` after
  loading the external BIN. None of those 47 code objects references a
  DTR, RTS, or serial-break control method. This is evidence that the supplied
  updater's inspected Python path has no separate line-toggle boot entry;
  it does not prove the CH340 wiring or unread bootloader behavior.
- A separate flasher implementation checks each response code, including the
  stock `0x82` accepted-descriptor response to `F2`, and sends `F5` only after
  a successful `F4` acknowledgement. It transferred the first standalone
  candidate to the tester on 2026-12-14, with all frames acknowledged; see
  [hardware flash validation](../hardware/flash-validation.md).
- The code that consumes the boot record and copies or validates the staged
  app is not in the supplied image. Recovery from a broken application is not
  established without a bootloader dump or a verified hardware entry path.

## Remaining work for a release image

1. Verify each HDMI breakout contact against the second-generation tester's
   20 scan channels in both USB-C orientations, especially unresolved HDMI
   pins 9 and 10, and establish the ground path.
2. Validate the existing standalone HDMI pin page, raw-channel view,
   retest, and navigation on a known-good unpowered HDMI port. The user
   reported pins 1–8 and 11–19; those mappings are still provisional until
   a live one-contact scan confirms them.
3. Obtain two matching full SWD reads and inspect the resident bootloader,
   overlapping first application sector, boot record, and failed app bytes.
   Establish a verified recovery route before another flash. The current
   black-screen unit does not answer an application-side `E1` ping.
4. After recovery, boot the standalone updater BIN on the physical unit and
   check the LCD, scan values, buzzer, buttons, power latch, and serial
   update path. The stock-linked extension and standalone source are separate
   offline candidates; neither has been validated running on hardware.
