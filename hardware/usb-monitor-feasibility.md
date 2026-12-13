# USB Monitor communication feasibility

The experimental USB Monitor shows VBUS, current, power, CC1/CC2, and D+/D−
DC voltages. A rise from about 5 V to above 5.5 V is labeled as an observed
VBUS step. It is not a decoded USB Power Delivery transaction or proof of USB
data exchange. The current page explicitly says `DC only / no packet decode`.

The reconstructed connector path switches test contacts through analog
selectors and samples ADC inputs. The MCU USBFS pins PA11/PA12 serve the
tester's USB connection to the PC; a separate digital route from the port
under test to USBFS has not been established. The onboard I²C3 bus serves a
power monitor, not USB-C communication.

To report actual communication, first trace the tested connector's CC1/CC2
and D+/D− contacts through the board and verify electrical levels and
protection. USB Power Delivery packet transmission and reception require an
appropriate CC/BMC interface. USB 2.0 enumeration or traffic requires a
digital D+/D− path to a suitable USB peripheral or interface. ADC voltages
alone cannot establish either result. Keep such labels out of the firmware
until the path exists and a known-good peer confirms packet exchange.

This work remains on `feature/usb-monitor` while the baseline firmware stays
on `main`.
