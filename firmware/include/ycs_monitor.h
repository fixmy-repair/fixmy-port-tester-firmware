#ifndef YCS_MONITOR_H
#define YCS_MONITOR_H

#include <stdint.h>

/* Supply Monitor screen from draw_supply_monitor at 0x1905C. */
void ycs_monitor_draw_base(uint8_t chinese);
void ycs_monitor_limit_sample(float bus_volts, volatile float *current_amps,
                              volatile float *power_watts);
void ycs_monitor_draw_primary(float bus_volts, float current_amps,
                              float power_watts);
/* Channels 12, 11, 10, and 13 respectively, from 0x16E64. */
void ycs_monitor_draw_aux_raw(uint16_t d_plus, uint16_t d_minus,
                              uint16_t cc1, uint16_t cc2);
void ycs_monitor_draw_temperature(int16_t celsius);
void ycs_monitor_draw_remove_cable(uint8_t chinese);

#endif
