# Stock second-generation sound path

The supplied `USBFIX_V0.4.6.bin` has a separate sound timer. These addresses
are from the stock image; `inspect_buzzer.py` executes the setup and callback
in Unicorn with mapped registers, without contacting a tester.

| Stock function | Behavior |
| --- | --- |
| `0xFB74` (`task1_init`) | Enables the TIMERA1 clock, sets period `0x20D`, routes source `0x106` to IRQ6, and starts the timer. |
| `0xFC6C` | Configures PB4 as an output and leaves it high while idle. |
| `0xD198` | Sound PWM callback on IRQ6; clears TIMERA1 interrupt flag 8. |
| `0xE490` | Sets the sound flag, delays for 300 units, then clears it. |
| `0xE4AC` | Two 100-unit sounds separated by 50 units. |

PB4 is configured with PCR low halfword `0x66`. The stock sound flag is at
`0x1FFF84FA`, and the 10-step phase counter is at `0x1FFF84F8`. When the flag
is clear, each callback sets PB4 high. When active, phase 1 resets PB4 low,
phases 2–9 set it high, and phase 10 sets then resets it low before resetting
the phase counter. This is a one-in-ten active-low PWM pattern. The stock
setup writes `0x1033` to `0x40015880` and `0x20D` to `0x40015804`.

The standalone app ports this to `firmware/buzzer.c`, using TIMERA IRQ6 and
the recovered PB4 configuration. A Type-C or Lightning test start requests
300 scheduler ticks of sound without blocking scanning. The sound output and
the exact physical duration have not yet been checked on the second-generation
tester. No sound is required for serial updater recovery.
