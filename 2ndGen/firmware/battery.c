/* Stock battery task 0xF9E8: 0.2*ADC5*2 + 0.8*previous, then four
 * quarter-volt bands starting at 3.2 V. */
#include "battery.h"

static uint8_t classify(float voltage)
{
    /* The stock comparison caps values above 4.2 V to level 3. An
     * exact 4.2 V reaches conversion and yields level 4. */
    if (voltage > 4.2f)
        return 3u;
    if (!(voltage >= 3.2f))
        return 0u;
    const float scaled = ((voltage - 3.2f) / 0.99999976f) / 0.25f;
    if (!(scaled >= 0.0f))
        return 0u;
    if (scaled > 255.0f)
        return 4u;
    return (uint8_t)(unsigned)scaled;
}

void gen2_battery_init(Gen2Battery *battery, float adc_ch5_voltage,
                       uint32_t now)
{
    if (battery == 0)
        return;
    battery->filtered_voltage = adc_ch5_voltage * 2.0f;
    battery->last_poll_tick = now;
    battery->level = 0u;
    battery->shutdown_requested = 0u;
}

int gen2_battery_poll(Gen2Battery *battery, float adc_ch5_voltage,
                      uint8_t charging, uint32_t now)
{
    if (battery == 0 || (uint32_t)(now - battery->last_poll_tick) < 500u)
        return 0;
    battery->last_poll_tick = now;
    const uint8_t old_level = battery->level;
    if (charging != 0u) {
        battery->level = (uint8_t)((battery->level + 1u) & 3u);
    } else {
        battery->filtered_voltage =
            adc_ch5_voltage * 0.2f * 2.0f +
            battery->filtered_voltage * 0.8f;
        battery->level = classify(battery->filtered_voltage);
        if (battery->filtered_voltage < 3.2f)
            battery->shutdown_requested = 1u;
    }
    return battery->level != old_level;
}
