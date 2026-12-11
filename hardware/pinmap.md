# Recovered MCU pin usage

This map comes from application calls in the supplied image, interpreted with
the matched HDSC 3.2.0 driver source and MCU register header. It is a software
pin map, not a continuity measurement. Function addresses are flash addresses
with the image loaded at `0xE000`.

| MCU pin or block | Observed use | Evidence |
| --- | --- | --- |
| PA0 | Rotary control push; short event 1, long event 2 | Input setup `0x1573C`, polling `0x15774`; user confirmed a pushable rotary control |
| PA5 / ADC1 channel 5 | Battery meter and low-battery decision input | ADC setup `0xFC34`; handler `0x18958` |
| PA9 | Charge-state input: a high reading selects charging animation and suppresses low-battery shutdown | `0x18958`; external polarity unverified |
| PB1 | High at startup, low on shutdown; likely power hold | `0x170C0`, `0x172BC`; electrical path unverified |
| PD2 | Pulsed at roughly 4 kHz for startup, button, and shutdown tone | `0x10812`, `0x107E4` |
| PA1 | One rotary direction; event 3 | Same polling routine; assembly confirms pin mask `0x0002` |
| PB0 | Opposite rotary direction; event 4 | Same polling routine; assembly confirms port 1, pin mask `0x0001` |
| PB10 | Input with pull-up; use not yet identified | `GPIO_Init(1, 0x0401, ...)` at `0x1573C` |
| PA13 / PA14 | MCU SWDIO / SWCLK; board pads labeled `DIO` / `CLK` are candidates | [HC32F460 datasheet pin table](https://oss-nc-beijing-2.cecloudcs.com/doc-ds/DS_HC32F460%E7%B3%BB%E5%88%97%E6%95%B0%E6%8D%AE%E6%89%8B%E5%86%8C_Rev1.5.pdf); pad routing is not continuity tested |
| PB11 / MD | Mode input; manufacturer specifies a high level when reset is released | [HC32F460 datasheet, pin usage](https://oss-nc-beijing-2.cecloudcs.com/doc-ds/DS_HC32F460%E7%B3%BB%E5%88%97%E6%95%B0%E6%8D%AE%E6%89%8B%E5%86%8C_Rev1.5.pdf); board routing unknown |
| PB5, PB6, PB7 | Alternate functions 42, 43, 40 for SPI3 | `0x17378`, SPI3 base `0x40020000` |
| PB8 | Display command/data select | `lcd_command` at `0x1650A` drives this pin low for command, then high |
| PB9 | Display reset | `0x1593C` drives low between delays, then high |
| PH2 | Output set high after display setup; likely panel enable or backlight | `0x15868`, `0x1593C`; exact external circuit unverified |
| PC6, PC7 | Alternate functions 49, 48 for I2C3 | `0x166A4`, I2C3 base `0x4004E800` |
| PC13, PC14, PC15 | Three-bit channel selector, values 0–7 | `0x1C708` toggles these pins for each channel |
| PA8 | Type-C test drive phase A; held low for seven ADC6 readings | `0x15118` output setup; `0x1D454` scan |
| PB15 | Type-C test drive phase B; held low for seven ADC6 readings | `0x15118` output setup; `0x1D454` scan |
| PB14 | Lightning test drive; also used in the Type-C final phase; initialized high | `0x15118` output setup and `GPIO_SetPins(1,0x4000)`; `0x1D454` scan |
| PB2, PC5, PC9 | Path control: all low on Type-C and Lightning pages, all high on Supply Monitor | `0x12AB2` output setup; `0x18DE0`, `0x1C1BC` reset; `0x1905C` set |
| PC10, PC11, PC12 | Four-mode selector; PC12 is initially driven high during connector setup, then configured low and driven low in each mode selection | `0x15118`, `0x1D058`, `0x1D114` |
| PA2–PA7, PC0–PC3 | ADC1 analog inputs: channels 2–7 and 10–13, with some enabled in separate setup phases | `0xFABC`, `0xFC34`, `0xF9FC`; HDSC ADC1 channel map |
| DMA1 | Channel 0 configured but disabled during SPI3 setup; later use unresolved | `0x17378`, DMA1 base `0x40053000` |
| TMRA1 / INT080 | About 100 Hz timer drives battery refresh, monitor updates, telemetry, and auto shutdown | Setup `0x1CF38`, callback `0x1CC40`; [timing derivation](shutdown-timer.md) |

The button routine samples every 10 ms while pressed. PA0 returns its long
event after more than 80 samples, while PA1 and PB0 use the same threshold to
latch their event until release. The reconstructed
[`ycs_buttons.c`](../firmware/src/ycs_buttons.c) implements this behavior.
The user confirmed that one control rotates up/down and presses to accept;
the direction corresponding to events 3 and 4 still needs an observed menu
sequence.

The display routine sends one byte at a time through SPI3. It resets the panel
on PB9, uses PB8 to select commands, sends an RGB565 initialization sequence,
and sets PH2 high after the display is on. Its recovered resolution is 240 by
284. The panel controller itself has not been identified. See
[`ycs_lcd.c`](../firmware/src/ycs_lcd.c).

The I2C3 initializer selects a 400 kbit/s clock with divider 2 and SCL time
setting 3. Its connected chips and signal routing have not been confirmed.

The two selector groups are implemented in
[`ycs_signal_select.c`](../firmware/src/ycs_signal_select.c). They describe
MCU output behavior; their external analog paths are not yet confirmed.
The separate [`ycs_connector_scan.c`](../firmware/src/ycs_connector_scan.c)
captures the original drive, ADC, and delay sequence and is called by the
offline prototype. The detection routine `0x11870` counts readings below
4000: it reports Lightning if at least four ADC7 readings and at most one
ADC6 reading meet that condition, or Type-C if fewer than four ADC7 and more
than seven ADC6 readings do. This interpretation has not been validated with
a continuity map or a replacement firmware running on the board.

The ADC1 setup at `0xFABC` enables channels 2, 3, 4, 6, 7, 11, and 12.
`0xFC34` configures channel 5, and `0xFBC4` enables it with eight-sample
averaging on channels 2–7, 11, and 12. `0xF9FC` later enables channels 10
and 13 for a detection phase. The conversion helper at `0x130BC` starts two
conversions and returns the selected channel's 12-bit reading. These phases
are represented in [`ycs_adc.c`](../firmware/src/ycs_adc.c). The Supply Monitor
update at `0x16E64` maps channel 12 to D+, 11 to D−, 10 to CC1, and 13 to
CC2. It converts each count using `3.3 / 4096` volts and displays two decimal
places. The external analog routing and channel calibration are unverified.

Correction on DMA1: the setup at `0x17378` initializes channel 0 and then
disables it. Its trigger value 300 maps to `EVT_SRC_SPI1_SPTI` in the HDSC
header, while the display's byte sends call `SPI_Trans` on SPI3. Therefore the
channel's later purpose is unresolved; the table entry above records the
association in the setup routine, not a demonstrated DMA display transfer.
