#ifndef GEN2_USART3_STARTUP_H
#define GEN2_USART3_STARTUP_H

#include <stdint.h>

typedef uint16_t (*Gen2Read16)(uint32_t address, void *context);
typedef void (*Gen2Write8)(uint32_t address, uint8_t value, void *context);
typedef void (*Gen2Write16)(uint32_t address, uint16_t value, void *context);
typedef uint32_t (*Gen2Read32)(uint32_t address, void *context);
typedef void (*Gen2Write32)(uint32_t address, uint32_t value, void *context);

typedef struct {
    Gen2Read16 read16;
    Gen2Write16 write16;
    Gen2Read32 read32;
    Gen2Write32 write32;
    Gen2Write8 write8;
    void *context;
} Gen2Usart3StartupBus;

/* Configure the stock USART3 link, leaving its interrupt disabled until the
 * caller installs an IRQ1 vector that invokes ota_usart3_service().
 * pclk1_hz is the already-configured PCLK1 frequency, not SystemCoreClock.
 */
int gen2_usart3_prepare(const Gen2Usart3StartupBus *bus, uint32_t pclk1_hz);
void gen2_usart3_enable_rx_irq(const Gen2Usart3StartupBus *bus);
Gen2Usart3StartupBus gen2_usart3_direct_startup_bus(void);

#endif
