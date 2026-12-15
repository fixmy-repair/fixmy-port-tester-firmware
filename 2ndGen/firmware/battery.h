#ifndef GEN2_BATTERY_H
#define GEN2_BATTERY_H

#include <stdint.h>

typedef struct {
    float filtered_voltage;
    uint32_t last_poll_tick;
    uint8_t level;
} Gen2Battery;

/* Stock task6 at 0xF9E8: ADC channel 5 is half the battery voltage.
 * PB10 low selects the four-step charging animation. Level 4 is the
 * stock's empty/error icon state. */
void gen2_battery_init(Gen2Battery *battery, float adc_ch5_voltage,
                       uint32_t now);
int gen2_battery_poll(Gen2Battery *battery, float adc_ch5_voltage,
                      uint8_t charging, uint32_t now);

#endif
