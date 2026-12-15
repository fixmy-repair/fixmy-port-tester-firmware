/* Stock task 3 samples ADC every 10 ticks; task 4 stores the previous
 * selection and advances the selector every 50 ticks. The scheduler visits
 * task 3 before task 4 when both are due. */
#include "scan_scheduler.h"
#include "scan_model.h"

static int gpio_bus_valid(const ScanGpioBus *bus)
{
    return bus != 0 && bus->read16 != 0 && bus->write16 != 0;
}

int scan_scheduler_prepare(ScanScheduler *state, const ScanAdcBus *adc_bus,
                           const ScanGpioBus *gpio_bus, uint32_t now,
                           uint32_t adc_poll_limit)
{
    if (state == 0)
        return 0;
    state->ready = 0u;
    if (!gpio_bus_valid(gpio_bus) ||
        !scan_adc_prepare(adc_bus) ||
        !scan_adc_sample(adc_bus, adc_poll_limit, state->adc) ||
        !scan_gpio_prepare(gpio_bus))
        return 0;
    state->last_adc_tick = now;
    state->last_select_tick = now;
    state->position = 0u;
    for (unsigned index = 0u; index < 20u; ++index)
        state->latest[index] = 3.3f;
    for (unsigned index = 0u; index < 7u; ++index)
        state->lightning_latest[index] = 3.3f;
    state->ready = 1u;
    return 1;
}

int scan_scheduler_poll(ScanScheduler *state, const ScanAdcBus *adc_bus,
                        const ScanGpioBus *gpio_bus, uint32_t now,
                        uint32_t adc_poll_limit)
{
    if (state == 0 || state->ready == 0u || !gpio_bus_valid(gpio_bus))
        return -1;
    int events = 0;
    if ((uint32_t)(now - state->last_adc_tick) >= 10u) {
        if (!scan_adc_sample(adc_bus, adc_poll_limit, state->adc))
            return -1;
        state->last_adc_tick = now;
        events |= 1;
    }
    if ((uint32_t)(now - state->last_select_tick) >= 50u) {
        /* scan_step records the ADC result for the previously selected
         * contact before changing the GPIO selector, as stock does. */
        const int lightning_slot = scan_lightning_slot(state->position);
        if (lightning_slot >= 0)
            state->lightning_latest[lightning_slot] =
                scan_lightning_result_from_adc(state->position, state->adc);
        (void)scan_step(&state->position, state->adc, state->latest);
        (void)scan_gpio_select(gpio_bus, state->position);
        state->last_select_tick = now;
        events |= 2;
    }
    return events;
}
