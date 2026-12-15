#ifndef GEN2_SCAN_SCHEDULER_H
#define GEN2_SCAN_SCHEDULER_H

#include <stdint.h>
#include "scan_adc.h"
#include "scan_gpio.h"

typedef struct {
    uint32_t last_adc_tick;
    uint32_t last_select_tick;
    uint8_t position;
    uint8_t ready;
    float adc[6];
    float latest[20];
    float lightning_latest[7];
} ScanScheduler;

/* Reproduce stock task-3 then task-4 initialization. Tick units are the
 * stock timer interrupt's units; its wall-clock interval remains unverified.
 * The first scan step selects position 1 without storing a result. */
int scan_scheduler_prepare(ScanScheduler *state, const ScanAdcBus *adc_bus,
                           const ScanGpioBus *gpio_bus, uint32_t now,
                           uint32_t adc_poll_limit);

/* One pass through the stock task order. Returns bit 0 for an ADC read and
 * bit 1 for a selector advance, or -1 for an ADC timeout/invalid bus. */
int scan_scheduler_poll(ScanScheduler *state, const ScanAdcBus *adc_bus,
                        const ScanGpioBus *gpio_bus, uint32_t now,
                        uint32_t adc_poll_limit);

#endif
