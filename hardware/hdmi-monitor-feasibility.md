# HDMI Monitor feasibility

The requested HDMI Monitor should distinguish four observations: HDMI +5 V,
the source reading an emulated EDID, activity on each of the three TMDS data
lanes, and activity on the TMDS clock. This is the behavior described for the
[CMI Chipmunk HDMI Tester](https://www.cmizapper.com/products/hdmi-tester.html).
Its EDID indicator confirms a read of its own emulated monitor identity;
the data indicators are separate from the EDID indicator.

The [Mozzwald HDMI breakout](https://mozzwald.com/product/hdmi2usbc-mechanic-t-824/)
is a passive HDMI-pin-to-USB-C-pin adapter intended for diode tests. It has no
EDID responder or TMDS detector. It could carry those signals to other
electronics, but the Tail Plug would have to supply the receiver/emulator
functions. Mozzwald warns against connecting an ordinary USB cable while its
adapter is plugged into an HDMI device.
The supplied Tail Plug board photographs show multiple analog-multiplexer
packages, but their nets cannot be established from the markings and visible
traces alone. They do not establish simultaneous digital access to DDC or a
high-speed TMDS sensing path.

## Sending and receiving data

The passive breakout can carry signals in either direction. Whether the Tail
Plug can exchange *data* through it depends on the electronics behind its
USB-C test contacts. In the recovered application,
[`ycs_connector_scan_type_c`](../firmware/src/ycs_connector_scan.c) pulls PA8,
PB15, or PB14 low for a test phase, selects one of seven channels with
PC13–PC15, and samples ADC6. It reads the DDC-mapped HDMI pins 15 and 16 as
separate DC samples in sequence. This proves neither an I²C input nor an
independently switchable, open-drain output on those contacts. The MCU's I²C3
pins PC6/PC7 currently talk to an onboard power-monitor chip at address 0x40;
their existence does not establish a connection to HDMI DDC. Likewise, the
USBFS pins PA11/PA12 serve the tester's PC connection, not a demonstrated
digital path to the port being tested.

For HDMI EDID, the source is the DDC I²C master and our tester must behave as
a sink: keep an EDID responder available on SCL/SDA, control HPD, receive the
source's request, and send valid EDID bytes back. A completed transaction,
rather than a voltage change on SCL/SDA, is the evidence for an EDID read. If
continuity and electrical measurements reveal independently controllable
digital paths, firmware can attempt that responder. If the paths are
measurement-only or cannot handle the DDC electrical levels and timing, an
active interface between the breakout and tester is required.

## Existing Tail Plug paths

| Requested observation | Existing evidence | Current capability |
| --- | --- | --- |
| HDMI +5 V, pin 18 | The reconstructed HDMI page maps pin 18 to Type-C scan slot 18, shared in software with HDMI pins 3, 8, and 13. | Not independently measurable through the current scan. The diode scan's powered-port safety is unverified. |
| HDMI HPD, pin 19 | The HDMI page maps it to Type-C scan slot 1. | The scan may show a DC value. A verified 5 V tolerant, controllable HPD output is not identified. |
| EDID read over DDC SCL/SDA, pins 15/16 | The HDMI page maps them to scan slots 4/3, which are ADC values produced by a multiplexed drive sequence. | No simultaneous bidirectional digital DDC path or EDID slave has been established. Slow DC samples cannot prove a completed EDID transaction. |
| TMDS data/clock activity | The current path is a multiplexed diode/ADC scan. | It has no established high-speed differential receiver or activity detector. A DC reading does not indicate video traffic. |

An HDMI sink supplies EDID over the two-wire DDC bus and asserts HPD when
EDID is available. TMDS has three high-speed data pairs and a clock pair.
[Analog Devices' HDMI reference design](https://www.analog.com/en/resources/reference-designs/circuits-from-the-lab/CN0422.html)
describes the DDC/HPD sequence and the differential lanes. This is why a
passive contact adapter alone cannot make the same assertions as the CMI tool.

## Proof required before firmware can report EDID or video activity

First, check the **disconnected adapter by itself** with a meter. The pairs
below follow its photographed silkscreen; report each measured resistance and
any unexpected connection between adjacent signals. HDMI 15 and 16 must be
checked separately, including for a short to each other and to ground.

The user reports that HDMI contacts 15, 16, 17, 18, and 19 show no continuity
to one another or to any other HDMI contact. The user also confirms continuity
for all five HDMI-to-USB-C pairs below. These observations establish adapter
wiring and isolation, not the Tail Plug's ability to drive or receive digital
data. The meter setup and measured resistances were not recorded.

| HDMI contact | Signal | Confirmed adapter USB-C contact | Present scan slot | User-reported tester-board trace |
| --- | --- | --- | --- | --- |
| 15 | DDC SCL | A06 | 4 | Pin 5 of front-side `HC4051` |
| 16 | DDC SDA | A07 | 3 | Pin 1 of the same `HC4051` |
| 17 | Ground | A08 | 2 | Pin 2 of an underside HC405x-type IC; exact marking pending |
| 18 | +5 V | A09 | 18 | Pins 1–4 of an IC read as `A04435`; individual resistances pending |
| 19 | HPD | A10 | 1 | Pin 2 of another HC4051-type IC; exact package pending |

The adapter continuity result verifies its passive mapping only. The separate
tester-board check is to trace USB-C A06, A07, and A10 to the MCU-facing
switches and their control pins, and determine whether SCL and SDA can be
read and pulled low independently **at the same time**. Checking a single
ADC path for continuity cannot establish that capability. Then:

The user traced **A06 / HDMI 15 (DDC SCL)** to pin 5 and **A07 / HDMI 16
(DDC SDA)** to pin 1 of the *same* board IC marked `HC4051 0020021 yxd24
10f`. With the standard 16-pin 74HC4051 pinout, these are channels `Y5` and
`Y4` respectively, and pin 3 is their common `Z` connection
([Nexperia datasheet](https://assets.nexperia.com/documents/data-sheet/74HC_HCT4051.pdf)).
The package identity and pin-1 orientation remain based on the user reading;
switch power rails, select wiring, any parallel paths, and destination of `Z`
still require verification. The two channels of a single 74HC4051 cannot be
connected to `Z` simultaneously. Thus this identified route alone cannot
support a live two-wire DDC exchange or an EDID responder, regardless of scan
software speed. Next trace this 4051's common pin 3 and check whether either
DDC line has an independent second route.

The user subsequently traced A08 to pin 2 of an underside switch IC and A10
to pin 2 of another HC4051-type IC. The earlier underside photo appears to
show a `74HC4052D`, whose pin 2 is channel `2Y2`, but a marked close-up is
needed to confirm which chip was probed ([Nexperia 4052 datasheet](https://assets.nexperia.com/documents/data-sheet/74HC_HCT4052.pdf)).
If A08 reaches only a mux channel, the HDMI DDC ground may not have a
continuous reference to tester ground; measure A08 to the board's labeled GND
pad with the battery and USB disconnected. A09 was reported continuous to
pins 1–4 of an IC read as `A04435`. An `AO4435` would be a P-channel power
MOSFET, not a DDC interface ([AOS datasheet](https://www.aosmd.com/sites/default/files/res/datasheets/AO4435.pdf));
the marking, pin-1 orientation, and separate resistance from A09 to each pin
must be verified before assigning it that function.

1. Verify whether the apparent shared scan slot is a software limitation or a
   shared electrical path, and record the selector state for each contact.
2. Measure the tester input range, source impedance, and protection on those
   paths before connecting a powered HDMI source. The present diode test
   deliberately drives lines and must not be reused as a live HDMI monitor.
3. To report **EDID read**, provide a 5 V tolerant open-drain DDC interface,
   an EDID responder, and a controlled HPD signal. Count a read only after the
   source has requested and received EDID bytes. Firmware can implement the
   responder only if independent digital routing and timing are confirmed;
   otherwise a small active adapter can provide it.
4. To report **TMDS activity**, add a suitable high-speed receiver or activity
   detector for each desired data lane and the clock. Its digital status can
   then be read by the Tail Plug. Sampling the existing ADC path is not a
   substitute for this circuit.
5. Validate each indicator against a known-good source, a source with video
   disabled, and a known-bad port. Only then add an HDMI Monitor page with
   live EDID/TMDS labels.

For the next bench proof, trace the tester's USB-C A06/SCL, A07/SDA, and
A10/HPD paths with the tester unpowered. Record which MCU pin or analog switch
each reaches, whether SCL and SDA can be connected
simultaneously, the switch supply voltage, and any series resistance or clamp
protection. Then use a current-limited bench setup and scope or logic analyzer
to verify DDC levels, the ability to release both lines high and pull them low
independently, and HPD control. Do not connect a powered HDMI source to the
present diode-scanning firmware for this experiment.

The current firmware's **HDMI 19Pin** page remains a passive diode/contact
view. No HDMI Monitor result should imply that an EDID read or live video was
observed until the hardware proof above is complete.
