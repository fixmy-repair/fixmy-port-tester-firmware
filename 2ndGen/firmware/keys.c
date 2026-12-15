/* Stock key initialization 0xECC8, tick handler 0xEDB0 and dispatch 0xED18.
 * UI event meanings are assigned by the caller. */
#include "keys.h"

#define GPIO_INPUT_A 0x40053800u
#define GPIO_INPUT_B 0x40053810u
#define GPIO_PWPR 0x40053bfcu
#define GPIO_PCR_BASE 0x40053c00u

_Static_assert(sizeof(Gen2Key) == 14u, "stock key record size");

static int valid(const ScanGpioBus *bus)
{
    return bus != 0 && bus->read16 != 0 && bus->write16 != 0;
}

static void configure_input(const ScanGpioBus *bus, unsigned port,
                            unsigned pin)
{
    void *context = bus->context;
    uint32_t pcr = GPIO_PCR_BASE + 0x40u * port + 4u * pin;
    bus->write16(GPIO_PWPR, 0xa501u, context);
    bus->write16(pcr,
                 (bus->read16(pcr, context) & (uint16_t)~0xd276u) | 0x44u,
                 context);
    bus->write16(pcr + 2u,
                 bus->read16(pcr + 2u, context) & (uint16_t)~0x100u,
                 context);
    bus->write16(GPIO_PWPR, 0xa500u, context);
}

void gen2_keys_init(Gen2Key keys[3])
{
    if (keys == 0)
        return;
    for (unsigned index = 0u; index < 3u; ++index) {
        keys[index].port = index == 2u ? 1u : 0u;
        keys[index].reserved1 = 0u;
        keys[index].pin = index == 1u ? 2u : 1u;
        keys[index].state = 0u;
        keys[index].event = 0u;
        keys[index].debounce = 0u;
        keys[index].hold = 0u;
        keys[index].release = 0u;
        keys[index].reserved12 = 0u;
        keys[index].reserved13 = 0u;
    }
}

int gen2_keys_gpio_prepare(const ScanGpioBus *bus)
{
    if (!valid(bus))
        return 0;
    configure_input(bus, 0u, 0u);
    configure_input(bus, 0u, 1u);
    configure_input(bus, 1u, 0u);
    return 1;
}

uint8_t gen2_keys_pressed(const ScanGpioBus *bus)
{
    if (!valid(bus))
        return 0xffu;
    const uint16_t a = bus->read16(GPIO_INPUT_A, bus->context);
    const uint16_t b = bus->read16(GPIO_INPUT_B, bus->context);
    return (uint8_t)(((a & 1u) == 0u ? 1u : 0u) |
                     ((a & 2u) == 0u ? 2u : 0u) |
                     ((b & 1u) == 0u ? 4u : 0u));
}

static void reset_record(Gen2Key *key)
{
    key->state = 0u;
    key->event = 0u;
    key->debounce = 0u;
    key->hold = 0u;
    key->release = 0u;
    key->reserved12 = 0u;
}

static void tick_one(Gen2Key *key, int pressed)
{
    if (key->debounce != 0u) {
        --key->debounce;
        return;
    }
    switch (key->state) {
    case 0u:
        if (pressed) {
            key->state = 1u;
            key->debounce = 10u;
        }
        break;
    case 1u:
        if (pressed) {
            key->state = 2u;
            key->event = 1u;
            key->hold = 0u;
        } else {
            reset_record(key);
        }
        break;
    case 2u:
        if (pressed) {
            ++key->hold;
            if (key->hold > 999u) {
                key->state = 3u;
                key->event = 2u;
                key->hold = 0u;
            }
        } else {
            key->state = 4u;
            key->debounce = 10u;
        }
        break;
    case 3u:
        if (!pressed)
            key->state = 7u;
        break;
    case 4u:
        key->state = pressed ? 2u : 7u;
        break;
    case 5u:
        if (!pressed) {
            key->state = 6u;
            key->debounce = 10u;
        }
        break;
    case 6u:
        key->state = pressed ? 5u : 7u;
        break;
    case 7u:
        if (pressed) {
            key->state = 8u;
            key->debounce = 10u;
        } else {
            ++key->release;
            if (key->release > 199u) {
                const uint8_t event = key->event;
                reset_record(key);
                key->event = event;
            }
        }
        break;
    case 8u:
        if (pressed) {
            key->state = 5u;
            key->event = 3u;
        } else {
            key->state = 7u;
        }
        break;
    default:
        break;
    }
}

void gen2_keys_tick(Gen2Key keys[3], uint8_t pressed_bits)
{
    if (keys == 0)
        return;
    for (unsigned index = 0u; index < 3u; ++index)
        tick_one(&keys[index], (pressed_bits & (1u << index)) != 0u);
}

uint8_t gen2_key_consume(Gen2Key *key)
{
    if (key == 0 || (key->state != 0u && key->state != 3u))
        return 0u;
    const uint8_t event = key->event;
    key->event = 0u;
    return event;
}
