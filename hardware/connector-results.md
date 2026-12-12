# Connector result behavior

The main loop calls connector detection (`0x11870`) and passes its 0/1/2
result to `0x1D454` every iteration. The one-byte edge tracker at `0x111C0`
starts a new test only when that result changes. A transition to zero updates
the tracker but does not clear the previous result screen. On a new Type-C
or Lightning result, the app draws the centered `Test...` overlay (`0x1CE74`),
runs the driven ADC scan, redraws the corresponding pin page, and overlays
measurements.
The original Type-C (`0x1C1BC`) and Lightning (`0x18DE0`) renderers also set
the active page state to 1 or 2 before applying display rotation. The
prototype now selects that page after a driven detection scan and redraws
through the menu renderer before overlaying measurements. This keeps the
next rotary event and Auto rotation tied to the displayed connector.
The button dispatcher at `0x166FC` treats a short press on either connector
page as a request to repeat the test; its page handler resets the edge state
before calling the scan path. Rotary navigation draws the destination page
without forcing a scan. The prototype uses the same edge tracking and resets
it on a connector-page short press. Thus a page can show its plain pin diagram
until detection changes or the user presses the knob.

The next offline build adds `ycs_connector_detect_activity` for the active
test page. It retains the original multi-contact classification first, then
accepts one ADC sample below 3000 counts as contact activity and assigns it
to the selected Type-C/HDMI or Lightning page. This addresses the user's
observation that the flashed prototype starts a test on VBUS but misses a
single grounded pin. Pressing the knob requests one additional scan while a
connector remains detected; releasing a probe leaves the last result visible.
These changes have compiled-emulator checks but still need live board tests,
including idle-noise and false-trigger checks.

The result routines at `0x15258`, `0x153C8`, `0x154D4`, and `0x155E0`
compare the measured millivolts after division by 1,000. Their shared
thresholds are 0.1, 0.4, 2.3, and 10 volts. The first routine was not
decompiled, so its Thumb assembly was traced. In particular, the double
comparison helpers at `0x20270` and `0x1FFFC` were run with sample inputs
from the supplied binary; the carry flag is set by the first for `a <= b`
and by the second for `a >= b`. This resolves the 0.1-volt branches:

| Display routine | Below 0.1 V | Above 0.1 through 2.3 V | Above 2.3, below 10 V | At least 10 V |
| --- | --- | --- | --- | --- |
| `0x15258`, Type-C signal rows | red `GND` | green numeric value | green `OL` | red `OL` |
| `0x153C8`, two Lightning rows | red numeric value | green numeric value | green `OL` | red `OL` |
| `0x154D4`, selected Type-C and Lightning rows | red numeric value | green numeric value | red `OL` | red `OL` |
| `0x155E0`, ground-sense rows | red `GND` | red `GND` until 0.4 V, then green numeric value through 2.3 V | green `OL` | red `OL` |

At exactly 0.1 V, `0x15258` selects a green numeric value. Its comparison
converts the float to double before comparing with the binary double 0.1;
an ADC-derived value may not land on that exact boundary. The prototype
implements these rules in `firmware/src/ycs_connectors.c`.
`recovered/compare_connector_result_colors.py` runs all four original result
routines and the rebuilt renderer for 11 voltage samples from 0 to 10 V. It
found that the original Type-C numeric branch is green throughout 0.1–2.3 V;
the previous red rendering was incorrect and has been fixed.
The original numeric formatter uses `%.3f` on a float32 voltage promoted to
double. `recovered/compare_connector_numeric.py` compares its emitted digits
with the rebuilt code for eight samples. At 412.5 mV and 2062.5 mV, the
original shows `0.412` and `2.062`; simply adding 0.5 to millivolts produced
the wrong final digit. The rebuilt formatter now rounds the promoted float32
voltage to three decimals, including these half-step cases.
Before drawing Type-C results, original routine `0x1C314` adds 10 mV to scan
slots 4, 3, 12, and 13 if all four exceed 3 mV. It modifies the stored scan,
so drawing again without a new scan applies another 10 mV. The reconstruction
now preserves that behavior. `recovered/compare_connector_results.py` executes
both binaries offline with distinct synthetic slot values, a 3 mV boundary,
and a repeated draw to compare routing and this adjustment.

The connector drive pins and external signal routing have not been
validated by a continuity map or replacement firmware running on the board.
The original Type-C scan averages four channel-2 readings into slot 18. Its
instructions at `0x1D640`–`0x1D692` compare that float average (in millivolts)
as a double with literal `0.2`, and subtract `0.2 mV` only when above the
threshold. The soft-float comparison and subtraction were executed from the
supplied image by `recovered/probe_softfloat.py`; the reconstruction now
preserves this small calibration offset.
The compiled scan phase order, ADC channel requests, millivolt values, and
detection thresholds pass `firmware/test_connector_scan.py` with peripheral
calls intercepted. That check does not establish external voltage levels.
The original page renderers also switch PB2, PC5, and PC9 together: the
Type-C (`0x1C1BC`) and Lightning (`0x18DE0`) pages drive all three low, while
Supply Monitor (`0x1905C`) drives all three high. The reconstruction now
applies those transitions when each page is drawn. Its compiled GPIO call
order is checked by `firmware/test_connector_init.py`; the external circuit
served by these pins is still untraced.
