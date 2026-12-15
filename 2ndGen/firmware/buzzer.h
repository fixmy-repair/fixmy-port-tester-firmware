#ifndef GEN2_BUZZER_H
#define GEN2_BUZZER_H

#include "scan_gpio.h"
#include "timer4_tick.h"

typedef struct {
    volatile uint8_t active;
    volatile uint16_t phase;
    uint32_t until_tick;
} Gen2Buzzer;

/* Stock PB4/TIMERA1 tone path, routed to IRQ6. Uses the 1 ms scheduler tick
 * for the 300 ms test-start sound. A failed setup leaves the app silent. */
int gen2_buzzer_prepare(const Timer4Bus *timer, const ScanGpioBus *gpio);
void gen2_buzzer_start(Gen2Buzzer *buzzer, uint32_t now,
                       uint32_t duration_ticks);
void gen2_buzzer_poll(Gen2Buzzer *buzzer, uint32_t now);
int gen2_buzzer_irq(const Timer4Bus *timer, const ScanGpioBus *gpio,
                    Gen2Buzzer *buzzer);

#endif
