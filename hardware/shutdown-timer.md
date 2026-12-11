# Shutdown timer and power control

The original application configures TMRA1 at `0x1CF38` with PCLK / 16,
down counting in sawtooth mode, and period `0xF423` (62,499). It signs the
underflow source `INT_SRC_TMRA_1_UDF` into `INT080_IRQn` at priority 3 and
starts the timer in the main routine after loading preferences.

The callback at `0x1CC40` was omitted from the decompiler output. Thumb
disassembly shows that it clears `TMRA_FLAG_UDF`, increments the 32-bit
inactivity counter at `0x1FFF8530`, and compares it against the shutdown
setting at `0x1FFF8542` multiplied by 3,000. If the setting is nonzero and
the counter meets the threshold, it calls the power-off routine at `0x172BC`.
The supported menu values, confirmed by the supplied screen photos and menu
handlers, are 1, 5, 10, and 0 (Never). The [HDSC reference manual](https://www.zlgmcu.com/data/upload/file/Utilitymcu/HC32F460-yhsc.pdf#page=114)
assigns TimerA to PCLK1. The recovered clock setup uses an 8 MHz crystal,
200 MHz PLL output, and PCLK1 divide by two; TimerA then divides by 16 and
counts 62,500 clocks per underflow. This gives approximately 100 underflows
per second. The live USB stream emitted 61 frames in six seconds while the
original `0x17AFC` routine sends after ten timer ticks, supporting this rate.
Thus the original `3,000 × value` timeout appears to be **30 seconds per
labeled minute**, not 60 seconds. The actual one-minute menu timeout has not
been measured directly on the device.
Any button event resets the inactivity counter in the original main loop.
The callback also advances independent counters. The battery refresh flag
fires at 50 ticks; the original Supply Monitor routine at `0x13404` refreshes
when its counter is greater than 50 (tick 51), and the telemetry routine at
`0x17AFC` sends after 10 ticks. The original ISR only increments the 32-bit
telemetry counter; `0x17AFC` resets it after seeing more than nine ticks. The
prototype now follows that split, including after a long blocking display
delay. Its compiled timer check covers ticks 9 and 10 and a 200-tick backlog.
`python recovered/compare_timer_irq.py` executes both original `0x1CC40`
and the rebuilt TimerA ISR in Thumb emulation. Seven cases match all five
counters, the refresh flag, the timer-clear arguments, and the shutdown
request at threshold. Both call power-off inside the interrupt.
The separate tick signals pace battery, measurement/display, and USB sends. Some other
counter uses are still being mapped.
The callback can be inspected with Arm `objdump -D -b binary -m arm
-M force-thumb --adjust-vma=0xe000 --start-address=0x1cc40
--stop-address=0x1ccc0 resources/Tail-YCS.bin`.

The original startup routine `0x170C0` configures PB1 as a high output.
The shutdown routine `0x172BC` calls the tone routine `0x107E4`, then drives
PB1 low. This strongly suggests a board power latch; its electrical path is
not yet verified. Routine `0x10812` configures PD2 as a low output, and
`0x107E4` toggles it 500 times with 125 microseconds high and low per cycle,
producing a roughly 4 kHz, 125 ms tone. Main startup and button handling
also call this tone routine. The original power-off routine has no one-shot
guard; the rebuilt one repeats the tone and PB1 write on each call as well.
A long PA0 push (button event 2) leads to the
same power-off routine in the menu state handlers.

The offline prototype implements the timer, GPIO setup, tone, button reset,
and long-push shutdown in `firmware/src/ycs_timer.c` and
`firmware/src/ycs_power.c`. The ISR calls power-off at the original threshold,
including the roughly 125 ms tone before PB1 is driven low. It has not been
run on the board.

The separate battery handler at `0x18958` reads ADC channel 5. When PA9
indicates no charging and the count is below `0x8F5`, it shows a low-battery
warning once per low interval on home screens, sounds a tone, waits two
seconds, sounds again, and redraws the home screen. At `0x8CA` or below it
calls the same power-off routine. The offline prototype now follows these
thresholds and reproduces the warning tones and red overlay. Its ADC helper
reports conversion failure separately so a timeout cannot trigger shutdown.
The ADC input and charging polarity still need validation on the board.
An offline Thumb test (`firmware/test_battery_safety.py`) now exercises the
compiled threshold decisions and power GPIO order with simulated ADC and
GPIO responses. It confirms that a conversion timeout does not request
shutdown and that the PB1 latch is driven low only after the shutdown tone;
it does not establish the physical latch or PA9 polarity. The timed refresh
also uses the original routine's single ADC5 and PA9 observations for both
the meter and safety decision; the compiled test checks this call count.
