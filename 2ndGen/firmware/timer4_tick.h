#ifndef GEN2_TIMER4_TICK_H
#define GEN2_TIMER4_TICK_H

#include <stdint.h>
#include "keys.h"

typedef uint16_t (*Timer4Read16)(uint32_t address, void *context);
typedef void (*Timer4Write8)(uint32_t address, uint8_t value, void *context);
typedef void (*Timer4Write16)(uint32_t address, uint16_t value,
                              void *context);
typedef uint32_t (*Timer4Read32)(uint32_t address, void *context);
typedef void (*Timer4Write32)(uint32_t address, uint32_t value,
                              void *context);

typedef struct {
    Timer4Read16 read16;
    Timer4Write8 write8;
    Timer4Write16 write16;
    Timer4Read32 read32;
    Timer4Write32 write32;
    void *context;
} Timer4Bus;

/* Stock TIMER4/IRQ0 setup. Call only after the app's IRQ0 vector is active. */
int timer4_tick_prepare(const Timer4Bus *bus);

/* The IRQ0 vector calls this after TIMER4 fires. The stock handler also
 * runs key debounce before incrementing the counter; that remains a separate
 * future UI integration. */
int timer4_tick_service(const Timer4Bus *bus, volatile uint32_t *tick);

/* Full stock IRQ0 order: acknowledge TIMER4, update the three key records,
 * then advance the scheduler tick. */
int timer4_tick_service_keys(const Timer4Bus *timer_bus,
                             volatile uint32_t *tick,
                             const ScanGpioBus *gpio_bus, Gen2Key keys[3]);

Timer4Bus timer4_direct_bus(void);

#endif
