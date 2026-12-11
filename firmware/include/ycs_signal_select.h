#ifndef YCS_SIGNAL_SELECT_H
#define YCS_SIGNAL_SELECT_H

#include <stdint.h>

void ycs_signal_select_init(void);
void ycs_select_channel(uint8_t channel);
void ycs_select_mode(uint8_t mode);
/* Three page-dependent route pins from 0x12AB2, 0x18DE0, 0x1905C, 0x1C1BC. */
void ycs_signal_path_init(void);
void ycs_signal_path_set_monitor(uint8_t monitor);
/* Supply Monitor mode alternation and hold flags from 0x13404. */
void ycs_monitor_mode_before_sample(void);
void ycs_monitor_mode_after_sample(float bus_volts, float current_amps);

#endif
