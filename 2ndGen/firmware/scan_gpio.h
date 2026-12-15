#ifndef GEN2_SCAN_GPIO_H
#define GEN2_SCAN_GPIO_H

#include <stdint.h>

typedef uint16_t (*ScanGpioRead16)(uint32_t address, void *context);
typedef void (*ScanGpioWrite16)(uint32_t address, uint16_t value,
                                void *context);
typedef struct {
    ScanGpioRead16 read16;
    ScanGpioWrite16 write16;
    void *context;
} ScanGpioBus;

/* Configure the six selector pins as the stock task4 initializer does. */
int scan_gpio_prepare(const ScanGpioBus *bus);
/* Apply one of the stock Type-C scanner's 20 selector states. Returns zero
 * without touching GPIO for an invalid position or bus. */
int scan_gpio_select(const ScanGpioBus *bus, unsigned position);
ScanGpioBus scan_gpio_direct_bus(void);

#endif
