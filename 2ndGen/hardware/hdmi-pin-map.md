# Second-generation HDMI breakout map

This worksheet records the user's contact checks on the **second-generation
YCS** tester with the Mozzwald breakout's skull/logo facing the tester
screen. The stock Type-C screen has 20 scanned contacts and four fixed GND
contacts. The iBridge A3 artwork was used only to identify the A/B orientation.
The first-generation YCS map is not used here.

## Confirmed USB-C orientation

As viewed on the tester, the **left** bank runs A12, A11, ... A01 from top
to bottom. The **right** bank runs B01, B02, ... B12 from top to bottom.
The screen's 20 readings therefore correspond to these contacts:

| Screen side | Contact order, top to bottom | Stock scan positions, top to bottom |
| --- | --- | --- |
| Left | A11 through A02 | 11 through 20 |
| Right | B02 through B11 | 10 through 1 |

A12, A01, B01, and B12 are the four fixed GND locations around the artwork;
they are not one of the 20 scan results.

## HDMI contact checks

The user reported the following direct breakout-to-tester correspondences.
"Reported" means a user contact check, not yet a repeatable powered-off
continuity and live scan verification. No HDMI pass/fail thresholds are
inferred from this table.

| HDMI pin | HDMI signal | USB-C contact | Stock scan position | Status |
| ---: | --- | --- | ---: | --- |
| 1 | TMDS Data2+ | B02 | 10 | reported |
| 2 | TMDS Data2 shield | B03 | 9 | reported |
| 3 | TMDS Data2- | B04 | 8 | reported |
| 4 | TMDS Data1+ | B05 | 7 | reported |
| 5 | TMDS Data1 shield | B06 | 6 | reported |
| 6 | TMDS Data1- | B07 | 5 | reported |
| 7 | TMDS Data0+ | B08 | 4 | reported |
| 8 | TMDS Data0 shield | B09 | 3 | reported |
| 9 | TMDS Data0- | B01 guessed | — | unverified |
| 10 | TMDS Clock+ | A12 guessed | — | unverified |
| 11 | TMDS Clock shield | A11 | 11 | reported |
| 12 | TMDS Clock- | A10 | 12 | reported |
| 13 | CEC | A09 | 13 | reported |
| 14 | Utility / HEAC+ | A08 | 14 | reported |
| 15 | DDC SCL | A07 | 15 | reported |
| 16 | DDC SDA | A06 | 16 | reported |
| 17 | DDC/CEC ground | A05 | 17 | reported |
| 18 | +5 V | A04 | 18 | reported |
| 19 | Hot-plug detect | A02 | 20 | reported |

HDMI pins 9 and 10 did not show a scan result. The proposed B01/A12
connections are **guesses** and remain absent from the firmware's pin-result
map. B10, B11, and A03 currently have no reported HDMI contact. Verify pins
9 and 10 by direct continuity with the unpowered breakout detached from the
tester, then by a one-contact ground check on the tester. In particular, a
data or clock signal tied to fixed GND would be unexpected and should not be
treated as established from the present observations.

The separate scan positions are supported by the stock application code.
Electrical independence of all HDMI contacts through this specific breakout
and tester still needs the one-contact checks. Keep the HDMI end disconnected
from any powered device during the checks.
