#ifndef GEN2_KEYS_H
#define GEN2_KEYS_H

#include <stdint.h>
#include "scan_gpio.h"

/* Matches the stock 14-byte key record layout. Key 0: PA0, 1: PA1, 2: PB0. */
typedef struct __attribute__((packed)) {
    uint8_t port;
    uint8_t reserved1;
    uint16_t pin;
    uint8_t state;
    uint8_t event;
    uint16_t debounce;
    uint16_t hold;
    uint16_t release;
    uint8_t reserved12;
    uint8_t reserved13;
} Gen2Key;

void gen2_keys_init(Gen2Key keys[3]);
int gen2_keys_gpio_prepare(const ScanGpioBus *bus);

/* Read active-low key inputs. Bit i is 1 when stock key i is pressed.
 * Returns 0xff for an invalid GPIO bus. */
uint8_t gen2_keys_pressed(const ScanGpioBus *bus);

/* Call once per TIMER4 tick, before incrementing the scheduler counter. */
void gen2_keys_tick(Gen2Key keys[3], uint8_t pressed_bits);

/* Stock task-2 dispatch condition; returns 0 or event 1/2/3 and clears it. */
uint8_t gen2_key_consume(Gen2Key *key);

#endif
