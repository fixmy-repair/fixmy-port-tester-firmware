#ifndef GEN2_LCD_SPI_STARTUP_H
#define GEN2_LCD_SPI_STARTUP_H

#include <stdint.h>

typedef uint16_t (*Gen2SpiRead16)(uint32_t address, void *context);
typedef void (*Gen2SpiWrite16)(uint32_t address, uint16_t value,
                               void *context);
typedef uint32_t (*Gen2SpiRead32)(uint32_t address, void *context);
typedef void (*Gen2SpiWrite32)(uint32_t address, uint32_t value,
                               void *context);

typedef struct {
    Gen2SpiRead16 read16;
    Gen2SpiWrite16 write16;
    Gen2SpiRead32 read32;
    Gen2SpiWrite32 write32;
    void *context;
} Gen2LcdSpiStartupBus;

/* Stock USBFIX_V0.4.6 SPI3/display bus setup at 0xBB1C. Call after the
 * clock tree is configured and before gen2_lcd_initialize(). Returns zero
 * without touching hardware if the bus is incomplete. */
int gen2_lcd_spi_prepare(const Gen2LcdSpiStartupBus *bus);
Gen2LcdSpiStartupBus gen2_lcd_spi_direct_startup_bus(void);

#endif
