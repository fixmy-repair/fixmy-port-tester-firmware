#ifndef GEN2_BOARD_GPIO_H
#define GEN2_BOARD_GPIO_H

#include "scan_gpio.h"

/* Stock early main GPIO sequence, before TIMER4 and scheduled tasks:
 * PA0 input, PB1 output/set, PB10 input, PB1 reset/PB2 set. The physical
 * purpose of PB1/PB2 is not established by this register trace. */
int gen2_board_gpio_early(const ScanGpioBus *bus);

/* Stock task setup later configures PB2 as output and sets it again. */
int gen2_board_gpio_task_start(const ScanGpioBus *bus);

/* Stock 0xF750 shutdown starts by setting PB1 and resetting PB2. This may
 * release the board power latch; it must precede any fallback MCU reset. */
int gen2_board_power_release(const ScanGpioBus *bus);

/* Stock LCD GPIO setup at 0x9AB0: PB9, PF2, PB8, PB5, in that order. */
int gen2_board_gpio_lcd(const ScanGpioBus *bus);

/* Stock task 1 uses PB4 as an active-low sound output, idle high. */
int gen2_board_gpio_buzzer(const ScanGpioBus *bus);

/* Read the PA0 input that stock main waits to remain high before its loop.
 * Returns -1 for an invalid bus. */
int gen2_board_button_high(const ScanGpioBus *bus);

#endif
