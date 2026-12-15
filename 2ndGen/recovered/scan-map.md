# Second-generation Type-C scan map

This map is reconstructed from the stock `USBFIX_V0.4.6.bin` at flash base
`0x5000`. `scan_next_type_c_position` (0x10B60) selects positions 1–20,
`store_type_c_measurement` (0x110C4) saves the resulting ADC value, and
`draw_type_c_result` (0x0AB6C) draws two banks of ten readings. The label
arrays start at image address `0x15050`. The result array starts at RAM address
`0x1FFF8118`; its Type-C section starts 0xE4 bytes later at `0x1FFF81FC`.
Each result slot occupies 0x20 bytes.

| Scan position | Type-C result slot | Stock display bank | Display label |
| ---: | ---: | --- | --- |
| 1 | 10 | right, bottom | R1+ |
| 2 | 11 | right | R1- |
| 3 | 12 | right | V |
| 4 | 13 | right | SBU |
| 5 | 14 | right | D- |
| 6 | 15 | right | D+ |
| 7 | 16 | right | CC2 |
| 8 | 17 | right | V |
| 9 | 18 | right | T2- |
| 10 | 19 | right, top | T2+ |
| 11 | 0 | left, top | R2+ |
| 12 | 1 | left | R2- |
| 13 | 2 | left | V |
| 14 | 3 | left | SBU |
| 15 | 4 | left | D- |
| 16 | 5 | left | D+ |
| 17 | 6 | left | CC1 |
| 18 | 7 | left | V |
| 19 | 8 | left | T1+ |
| 20 | 9 | left, bottom | T1- |

The firmware records **20 separate readings**. It draws the four outer GND
labels without allocating measured Type-C slots for them. The numbered USB-C
contacts and the HDMI breakout contacts still need a physical continuity map
for each insertion orientation; this table alone does not establish one.

The scan selects its channel with GPIO PA8, PB15, PB14, and PC13–PC15. The
selector cases for positions 1–20 have distinct combinations. Positions
1–8 and 13–20 use eight-way address combinations; positions 9–12 use four.
Some positions store a raw ADC result while others subtract another ADC
reading before saving. The exact stimulus circuit and voltage reference need
hardware confirmation before interpreting an HDMI diode value.

The table below records the **calls in the stock binary**, not assumed
electrical high/low levels. `S` means `FUN_0000b614` writes that GPIO bit via
the register at `0x4005380A`; `R` means `FUN_0000b678` writes it via
`0x40053808`. The PC13–PC15 column is ordered PC15, PC14, PC13. The case
switch at `0x10B60` produces the same 3-bit pattern in each bank.

| Scan positions | PA8 | PB15 | PB14 | PC15/PC14/PC13 pattern |
| --- | --- | --- | --- | --- |
| 1–8 | S | R | R | SSS, SSR, SRS, SRR, RSS, RSR, RRS, RRR |
| 9–12 | R | S | R | SSS, SSR, SRS, SRR |
| 13–20 | R | R | S | SSS, SSR, SRS, SRR, RSS, RSR, RRS, RRR |

This establishes unique firmware selection states. It does **not** by itself
establish that every HDMI breakout contact reaches a unique measurement path;
that still depends on the second-generation tester's wiring and insertion
orientation. The Unicorn check in `../firmware/test_probe_emulated.py` executes
the stock selector for all 20 positions, confirms this GPIO call sequence,
and verifies the counter wraps to position 1.

`../firmware/scan_gpio.c` configures the six selector pins, then applies those
writes through the stock 16-bit GPIO set/reset registers. Thumb emulation
compares the stock task-4 pin setup and ordered selector writes for all 20
positions. The electrical polarity and HDMI contact map remain unverified on
hardware.

The stock scheduler at `0xFD1C` visits task 3 (ADC read, period 10 ticks)
before task 4 (save the previous position and select the next, period 50
ticks). Both use the timer counter at RAM `0x1FFF8008`, incremented by the
interrupt handler at `0x10130`. `../firmware/scan_scheduler.c` reproduces
that order with a caller-supplied counter. Its test exercises a shared tick,
prior-position storage, and the startup sentinel. The tick's duration in
wall-clock time and the GPIO-to-HDMI contact map still need hardware checks.

The source record for a scan step is at RAM `0x1FFF852C`. Scan positions 1–8
save its float at offset `+0x10`; positions 9–12 save `+0x10 - +0x08`;
positions 13–20 save `+0x10 - +0x04`. The diagnostic extension displays the
stock-computed result for each position, so its values are not the ADC's raw
conversion counts. The store routine writes each latest result at slot `+4`;
the five-sample finalizer writes the displayed average at slot `+0x1C`.
Unicorn execution of the stock store routine confirmed all 20 slot
destinations and the three arithmetic paths using seeded ADC values.
The scan callback stores the reading for the *previously selected* position,
then advances and writes the GPIO pattern for the next position. Position zero
is the startup sentinel: its first callback selects position one without
storing a result. The portable source's `scan_step` was compared with the
stock callback across 22 consecutive ticks, including wraparound.

The measurement service at `0x5FB8` requests six ADC conversions from the
peripheral at `0x40040000`. Its setup uses channel mask `0xFC` (bit positions
2–7). Six 16-bit counts are copied in ascending enabled-channel order to RAM
`0x1FFF8520`, then converted to six floats at `0x1FFF852C` by
`volts = count × 3.305 / 4096`. Unicorn execution with synthetic ADC counts
confirmed the formula and buffer order. The downstream uses found so far are:

`../firmware/scan_adc.c` configures ADC1 channels 2–7 and their sample
registers, starts a conversion, polls completion, reads six counts, and scales
them with the recovered formula. Its mocked-register test also compares the
converted voltages with the stock measurement service. This does not
calibrate the physical analog circuit.

| Float index | Buffer offset | Observed use |
| ---: | ---: | --- |
| 0 | `+0x00` | not yet resolved |
| 1 | `+0x04` | subtraction for scan positions 13–20 |
| 2 | `+0x08` | subtraction for scan positions 9–12 |
| 3 | `+0x0C` | battery/power monitor |
| 4 | `+0x10` | primary value for all 20 positions |
| 5 | `+0x14` | Lightning sample path for selected positions |

These are ADC *buffer* indices. The physical MCU pins and analog board nets
need hardware confirmation.

The stock insertion check at `0xEA88` scans those 20 latest results at
slot `+4` and reports inserted when **any** value is below 3.0 V. Its
caller at `0x1096C` starts a Type-C test when that inserted state changes
from absent to present. An emulator check seeded each slot separately and
confirmed that all 20 can trigger the insertion check. This does not prove
that every HDMI breakout contact reaches a distinct physical scan path.

`finalize_type_c_samples` (0x10294) accumulates five samples per slot and
classifies their average. The classifier computes the population standard
deviation of those five samples (via the routine at `0x11534`); a spread above
about 0.20 V is anomalous. A stable average at or above 3.0 V is open, and a
stable average at or below 0.08 V is ground. Representative boundary cases
were executed in Unicorn against the stock classifier. It treats opens as
acceptable for selected Type-C signals. These Type-C pass/fail rules should
not be applied to HDMI without a measured reference pattern.
The stock renderer uses result state 0 for a numeric voltage, 1 for a red
`OL`, 2 for a blue `OL`, and 3 for a red `GND`. These states are not simply
raw voltage buckets; the finalizer applies signal-specific expectations.
Unicorn execution with seeded samples reached all four states and the HDMI
diagnostic rendered each state accordingly.
The stock finalizer copies each slot's latest value on five calls; a sixth
call computes the averages and states, then clears its active and count bytes.
The portable `ScanTypeCState` capture routine matches this six-call sequence
in an emulator comparison of all 20 sample histories and final outputs.

The Type-C finalizer converts a classified open (`1`) to accepted open (`2`)
for result slots 0–3, 6–13, and 16–19. It keeps slots 4, 5, 14, and 15 as
anomalous opens. These four slots are the two D−/D+ pairs. The portable
`../firmware/scan_model.c` reproduces this rule; its emulator comparison
checks every slot against stock. This is a **Type-C rule**, not an HDMI pin
expectation.

The stock UI has page IDs 0–4 (welcome, summary, testing, Type-C, Lightning).
There is no HDMI page in the supplied application. The three button handlers
are at 0xEAE0, 0xEB78, and 0xEC20. A short press on buttons 2 and 3 starts
Type-C and Lightning testing, respectively. Button 1 short press only logs an
event in this code path. Its full role needs verification before assigning it
to HDMI navigation.
