#ifndef YCS_POWER_MONITOR_H
#define YCS_POWER_MONITOR_H

#include <stdint.h>

#define YCS_POWER_MONITOR_I2C_ADDRESS 0x40u

typedef struct {
    uint16_t bus_voltage_raw;
    uint16_t current_raw;
    uint16_t power_raw;
} ycs_power_sample_t;

/* Register transactions reconstructed from image 0x13DA0/0x13E20. */
int ycs_power_monitor_read16(uint8_t reg, uint16_t *value);
int ycs_power_monitor_write16(uint8_t reg, uint16_t value);
int ycs_power_monitor_init(void);
int ycs_power_monitor_sample(ycs_power_sample_t *sample);

/* Display scaling observed at 0x14444, 0x144B4 and 0x14544. */
float ycs_power_bus_volts(uint16_t raw);
float ycs_power_current_amps(uint16_t raw);
float ycs_power_watts(uint16_t raw);

#endif
