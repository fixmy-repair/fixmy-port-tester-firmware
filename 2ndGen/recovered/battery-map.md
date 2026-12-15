# Stock second-generation battery display

The stock task-6 callback at `0xF9E8` runs every 500 scheduler ticks. Its ADC
record starts at RAM `0x1FFF852C`; channel 5 is the float at offset `+0x0C`.
Initialization at `0xFB20` stores twice that reading as the starting battery
voltage at `0x1FFF8488`. This factor of two suggests a voltage divider.

When PB10 is high, the periodic callback applies
`filtered = 0.2 * ADC5 * 2 + 0.8 * previous`. It converts the filtered
voltage into quarter-volt bands starting at 3.2 V. Values above 4.2 V are
forced to level 3; an exact 4.2 V reaches conversion and yields level 4,
which the stock drawing code treats as an empty/error icon. PB10 low instead
advances a four-step charging animation every poll. After filtering, a voltage
below 3.2 V with PB10 high calls the stock shutdown entry at `0xF750` and
sets RAM byte `0x1FFF8485` to 1. The standalone battery model now latches a
shutdown request under that condition; the linked app uses its existing
PB1/PB2 power-release path in the same poll.

`inspect_battery.py` executes the stock callback on seeded ADC and PB10
inputs, stubbing display and shutdown. `firmware/test_battery_emulated.py`
compares the standalone filter, level, and shutdown request to stock behavior
across eleven voltage points, a smoothing case, the charging path, and the
3.2 V threshold. The stock shutdown routine is stubbed during comparison so
its call can be counted without entering its reset loop. This does not
measure the physical ADC voltage or prove the battery divider ratio on a
second-generation tester.
