# HDMI pin diagnostics

The target accessory is the [Mozzwald HDMI Breakout Adapter for Mechanic
T-824](https://mozzwald.com/product/hdmi2usbc-mechanic-t-824/), SKU
`HDMI-T824-01`. It connects the contacts of a male HDMI plug to a female USB-C
receptacle so a connector tester can make diode-style measurements on an HDMI
port. This is a pin-test breakout, not a DisplayPort Alt Mode or
HDMI video adapter.

The manufacturer specifies the Mechanic T-824. The user reports that the
adapter works with their original YCS Tail Plug. The adapter's silkscreen
maps HDMI pins 1–10 to Type-C B11–B02 and pins 11–19 to Type-C A02–A10.
The new offline [HDMI page](../firmware/src/ycs_hdmi.c) uses that map and the
recovered [Type-C scan](../firmware/src/ycs_connector_scan.c). It labels every
HDMI pin and reports a raw diode-style reading; it does not classify a port
as good or bad.

The next offline build colors HDMI readings using the recovered Type-C voltage
cutoffs. Non-ground pins show red `GND` below 0.10 V, green numeric readings
through 2.3 V, yellow `OL` above 2.3 V and below 10 V, and red `OL` at 10 V
or higher. Pin 17, the expected ground, shows green below 0.10 V, yellow for
other readings below 10 V, and red `OL` at 10 V or higher. Yellow is an HDMI
display choice; the original Type-C signal renderer colors the 2.3–10 V `OL`
branch green. These are display cues, not validated pass/fail limits. In the user's paired
photos, the HDMI page reports 1.068 V on pin 17 and 0.000 V on pins 15 and 16;
those observations need independent contact and continuity measurements before
they can be interpreted as faults.

| HDMI pins | USB-C contacts | YCS scan slots |
| --- | --- | --- |
| 1–10 | B11–B02 | 10, 11, 18, 14, 13, 12, 17, 18, 6, 5 |
| 11–19 | A02–A10 | 9, 8, 18, 16, 4, 3, 2, 18, 1 |

HDMI pins **3, 8, 13, and 18** all resolve to Type-C scan slot 18. The page
shows the same value at those pins; it cannot diagnose them individually
using the present scan. The user recalls checking the board and finding
these contacts physically separate, but the test points and continuity results
have not been recorded. Their software readings remain shared until
independent scan routing is established. A recorded continuity map is needed
before interpreting results or using the replacement firmware on an HDMI port.
The test current, voltage, stimulus polarity, and ground reference at the
adapter pins also remain unmeasured.

Before a device-facing test:

1. Trace each HDMI pin to the adapter's USB-C contact with a continuity meter,
   with the adapter disconnected from the tester and the HDMI device.
2. Verify which USB-C contacts the YCS tester can drive and measure in each
   scan phase. Confirm whether all 19 HDMI contacts are individually observable.
3. Measure the tester's stimulus polarity, open-circuit voltage, and
   short-circuit current at the mapped contacts. Compare these with the
   adapter's intended T-824 behavior before attaching an HDMI device.
4. Establish model-specific, known-good diode-reading patterns and classify
   grounded, open, and anomalous pins. A single universal threshold may mark
   legitimate open pins as faults.
5. Validate the new page and its readings on the board. Only add fault
   classification after the measured behavior and known-good patterns agree.

The adapter maker warns against connecting an ordinary USB cable while the
adapter is plugged into an HDMI device. For diode measurements, the HDMI
device under test should be unpowered.

## Flash status (2026-12-16)

The remap build (`prototype-hdmi-remap-20261215.bin`, SHA-256
`39d33a7067cff0f54096197e8c7fdc83c0e9ac27a7a4778a47a716df576624a3`) is
flashed to the store unit (DESKTOP-REPAIRS, COM4, via
`protocol.flash_direct --write`): boot/update mode confirmed, 183/183 blocks
acknowledged, post-reboot identity readback `YCS/Tail/Y10.0`
(SHA-256 `a5509348…e42922`) and application `OY` response. Flash log:
`C:\Tools\fixmy-port-tester\flash-remap-20261216-074716.log`. The screen is
not trusted for diagnosis until the physical breakout re-test confirms each
pin's displayed color against the table above, including `OL` on pin 11 and
the shared ground group at 3/8/13/18.
