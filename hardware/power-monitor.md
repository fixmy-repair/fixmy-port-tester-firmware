# I²C power-monitor path

The original application uses I2C3 at address `0x40`. At `0x145CC` it writes
`0x45FF` to register 0 and `0x091A` to register 5. It later reads register 2
for bus voltage (`0x14444`), register 4 for current (`0x144B4`), and register
3 for power (`0x14544`). Each 16-bit value is read high byte first using the
I²C transactions at `0x13DA0` and `0x13E20`.
The shipped application's direct calls to those two transaction wrappers
occur only in `0x145E4` and `0x14612`, both with address `0x40`. No other
application-level I²C slave is evident from these direct calls.
The receive wrapper restores ACK after a transaction, including an address
failure; the reconstructed driver now does the same. A one-byte receive
requests NACK before addressing, although the normal register reads use two
bytes.

This is an [INA226-compatible register map](https://www.ti.com/lit/ds/symlink/ina226.pdf).
The same datasheet specifies 1.25 mV per bus-voltage bit, matching the
binary's `1.25 / 1000` scaling at `0x14444`. The binary also contains `0.18`
and `25.0` factors for current and power, consistent with INA226 current-LSB
and power-LSB conventions. The physical IC marking has not yet been confirmed.
The two `R006` resistors visible in the board photo are shunt candidates;
their circuit topology has not been measured.
Using the datasheet's calibration equation, `0x091A` and a `0.18 mA` current
LSB imply about `12.2 mΩ` of shunt resistance. Two `R006` resistors in series
would be close to that value, but their electrical connection is unverified.

[`ycs_power_monitor.c`](../firmware/src/ycs_power_monitor.c) reconstructs the
register read/write sequence, initialization values, raw sample order, and
the three scaling functions. Voltage is `raw × 1.25 / 1000` volts; power is
`raw × 0.18 × 25 / 1000` watts. The original current function multiplies the
unsigned raw value by `0.18`, subtracts one for certain decimal digits,
clamps negative results, then divides by `1000`; this unusual adjustment is
reproduced from the instructions at `0x144D8`–`0x14532`. Raw registers remain
available for calibration checks against the connected unit.
`recovered/compare_power_scaling.py` executes the original and rebuilt
voltage, current, and power conversion routines with synthetic register
values. Their float32 results agree bit for bit across 19 values for each
path and 301 consecutive values around the current adjustment boundary.

## Live application telemetry

With the original application running on the connected Tail Plug, a six-second
Supply Monitor capture returned 60 idle frames (all zero). With a USB load
connected, a second six-second capture returned 61 frames. A representative
frame was `000006cc00001354`: unsigned big-endian values `1740` and `4948`.
The application's model 4, command 5 payload uses current in 0.1 mA units
(`1740 / 10000 = 0.1740 A`) and voltage in millivolts
(`4948 / 1000 = 4.948 V`). The frames were sent at approximately 10 Hz.
The original `0x17AFC` routine serializes cached voltage and current after
its 10-tick counter passes 9; the `0x13404` monitor routine refreshes those
cached measurements when its counter at `+0x20` passes 50 (tick 51). A
separate counter at `+0x14` controls the input mode switch. A USB ping resets
only the mode counter. The original timer interrupt also wraps that counter
after 10,000 ticks. The USB stream can therefore repeat one measurement
for several frames. The prototype uses separate timer signals for all three
operations.
The capture used [`capture_monitor.py`](../protocol/capture_monitor.py), which
temporarily enables streaming and disables it in a `finally` block. This
confirms the USB payload interpretation at nonzero load. The user photographed
the display under the same load: `4.951 V`, `0.172 A`, and `0.855 W`. The small
difference from the serial readings is consistent with samples taken at
different times. The photograph also shows D+ `2.73 V`, D− `2.74 V`, CC1/CC2
`0.40 V`, and `24°C`. The reconstructed source samples ADC channels 12, 11,
10, and 13 and refreshes the OTS temperature on each monitor update, but
those paths have not been run on the board.
Offline execution of the original auxiliary renderer at `0x16E64` shows that
it skips all four ADC reads at VBUS at or below 3 V and displays `0.00V` in
each field. Above 3 V, it samples channels 10–13, converts each using float32
stages `raw × 3.3 / 4096 × 1000 / 1000`, and formats two decimal places.
It draws temperature first and omits it when the integer part is zero.
`recovered/compare_monitor_aux.py` compares those text draws with the rebuilt
Thumb code, including the photographed readings and 256 raw ADC inputs.
The primary screen update at `0x112AC` uses a six-byte `%.3f` buffer, so a
two-digit value is shown with only two fractional digits. It beeps and draws
`SHORT`/`CIRCUIT` when bus voltage exceeds 36 V or when current exceeds the
binary double threshold 6.8 A while bus voltage exceeds 3 V. At zero bus
voltage, it clears cached current and power. If current exceeds 6.8 A at bus
voltage at most 3 V, it clears cached current and displays zero. The rebuilt
code follows these branches; `recovered/compare_monitor_primary.py` compares
eight executed original and rebuilt cases offline.

## Automatic input mode

The same `0x13404` refresh routine calls `0x1D114` to drive PC10–PC12.
Its mode byte starts at zero in the recovered initialized RAM and toggles
between zero and one before a monitor sample when both hold flags are clear.
A bus reading above 6 V sets a voltage hold. A current reading above 1 A
sets a current hold; a reading at or below binary double `0.1` A clears both
holds. Between 0.1 and 1 A, the current hold keeps its prior value. The
original promotes the float current to double for the 0.1 comparison, so
float32 `0.1` itself is slightly above the double threshold. The prototype
now follows that call and threshold sequence. The compiled GPIO transitions
pass `firmware/test_monitor_mode.py`; the external circuit and live mode
behavior remain unverified.
