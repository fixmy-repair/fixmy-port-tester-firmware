/* Portable part of the second-generation stock scan path.
 *
 * This has no GPIO or ADC register access. Hardware drivers and the physical
 * breakout map still need verification before a standalone app can use it.
 */
#include "scan_model.h"

uint8_t scan_selector_bits(unsigned position)
{
    if (position < 1u || position > 20u)
        return 0xffu;
    unsigned address;
    unsigned bank;
    if (position <= 8u) {
        bank = 1u;             /* PA8 */
        address = position - 1u;
    } else if (position <= 12u) {
        bank = 2u;             /* PB15 */
        address = position - 9u;
    } else {
        bank = 4u;             /* PB14 */
        address = position - 13u;
    }
    return (uint8_t)(bank | ((~address & 7u) << 3));
}

uint8_t scan_step(uint8_t *position, const float adc[6], float latest[20])
{
    if (position == 0 || adc == 0 || latest == 0)
        return 0xffu;
    const unsigned current = *position;
    if (current >= 1u && current <= 20u)
        latest[scan_result_slot(current)] = scan_result_from_adc(current, adc);
    const unsigned next = current >= 20u ? 1u : current + 1u;
    *position = (uint8_t)next;
    return scan_selector_bits(next);
}

int scan_result_slot(unsigned position)
{
    if (position < 1u || position > 20u)
        return -1;
    return position <= 10u ? (int)position + 9 : (int)position - 11;
}

int scan_lightning_slot(unsigned position)
{
    if (position >= 13u && position <= 18u)
        return (int)(18u - position);
    return position == 19u ? 6 : -1;
}

float scan_lightning_result_from_adc(unsigned position, const float adc[6])
{
    return scan_lightning_slot(position) >= 0 && adc != 0 ? adc[5] : 0.0f;
}

float scan_result_from_adc(unsigned position, const float adc[6])
{
    if (position < 1u || position > 20u || adc == 0)
        return 0.0f;
    if (position <= 8u)
        return adc[4];
    if (position <= 12u)
        return adc[4] - adc[2];
    return adc[4] - adc[1];
}

float scan_adc_volts(uint16_t count)
{
    return (float)count * 3.305f / 4096.0f;
}

uint8_t scan_classify_samples(float average, const float samples[5])
{
    if (samples == 0)
        return 1u;
    float sum = 0.0f;
    for (unsigned i = 0; i < 5u; ++i)
        sum += samples[i];
    const float mean = sum / 5.0f;
    float squared_spread = 0.0f;
    for (unsigned i = 0; i < 5u; ++i) {
        const float difference = samples[i] - mean;
        squared_spread += difference * difference;
    }
    /* The stock routine takes sqrt(population variance) and compares it to
     * 0.20 V. Squaring that positive threshold avoids a libm dependency. */
    if (!(squared_spread / 5.0f <= 0.2f * 0.2f))
        return 1u;
    if (!(average < 3.0f))
        return 1u;
    return average > 0.08f ? 0u : 3u;
}

void scan_finalize_type_c(const float samples[100], float averages[20],
                          uint8_t states[20])
{
    if (samples == 0 || averages == 0 || states == 0)
        return;
    for (unsigned slot = 0; slot < 20u; ++slot) {
        const float *five = samples + slot * 5u;
        float sum = 0.0f;
        for (unsigned i = 0; i < 5u; ++i)
            sum += five[i];
        const float average = sum / 5.0f;
        averages[slot] = average;
        uint8_t state = scan_classify_samples(average, five);
        /* Stock Type-C treats opens on every slot except the four D lines
         * as an accepted open. HDMI expectations must be measured separately.
         */
        if (state == 1u && slot != 4u && slot != 5u &&
            slot != 14u && slot != 15u)
            state = 2u;
        states[slot] = state;
    }
}

void scan_capture_type_c(ScanTypeCState *state)
{
    if (state == 0 || state->active == 0u)
        return;
    if (state->capture_count == 5u) {
        scan_finalize_type_c(state->samples, state->averages, state->states);
        state->active = 0u;
        state->capture_count = 0u;
        return;
    }
    for (unsigned slot = 0; slot < 20u; ++slot)
        state->samples[slot * 5u + state->capture_count] =
            state->latest[slot];
    ++state->capture_count;
}

uint8_t scan_finalize_lightning(const float samples[35], float averages[7],
                                uint8_t states[7])
{
    if (samples == 0 || averages == 0 || states == 0)
        return 0u;
    uint8_t stable = 1u;
    for (unsigned slot = 0u; slot < 7u; ++slot) {
        const float *five = samples + slot * 5u;
        float sum = 0.0f;
        for (unsigned sample = 0u; sample < 5u; ++sample)
            sum += five[sample];
        const float average = sum / 5.0f;
        averages[slot] = average;
        uint8_t state = scan_classify_samples(average, five);
        if (state == 1u && (slot == 2u || slot == 3u || slot == 6u))
            state = 2u;
        states[slot] = state;

        float squared_spread = 0.0f;
        for (unsigned sample = 0u; sample < 5u; ++sample) {
            const float difference = five[sample] - average;
            squared_spread += difference * difference;
        }
        if (!(squared_spread / 5.0f <= 0.2f * 0.2f))
            stable = 0u;
    }
    return stable;
}

void scan_capture_lightning(ScanLightningState *state)
{
    if (state == 0 || state->active == 0u)
        return;
    if (state->capture_count == 5u) {
        const uint8_t stable = scan_finalize_lightning(
            state->samples, state->averages, state->states);
        state->capture_count = 0u;
        state->active = stable ? 0u : 1u;
        return;
    }
    for (unsigned slot = 0u; slot < 7u; ++slot)
        state->samples[slot * 5u + state->capture_count] =
            state->latest[slot];
    ++state->capture_count;
}
