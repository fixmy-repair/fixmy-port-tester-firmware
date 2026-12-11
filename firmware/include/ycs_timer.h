#ifndef YCS_TIMER_H
#define YCS_TIMER_H

#include <stdint.h>

void ycs_timer_init(void);
void ycs_timer_start(void);
void ycs_timer_set_shutdown_minutes(uint8_t minutes);
void ycs_timer_note_button(void);
/* Original ISR counters: 50 ticks for battery, separate 51-tick mode and
 * measurement counters, and 10 ticks for USB telemetry. */
uint8_t ycs_timer_take_refresh(void);
uint8_t ycs_timer_take_monitor(void);
uint8_t ycs_timer_take_mode(void);
void ycs_timer_reset_mode(void);
uint8_t ycs_timer_take_telemetry(void);

#endif
