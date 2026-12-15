#ifndef GEN2_LCD_INIT_H
#define GEN2_LCD_INIT_H

#include <stdint.h>

typedef int (*Gen2LcdInitStep)(void *context);
typedef void (*Gen2LcdInitPin)(uint8_t port, uint16_t pin, void *context);
typedef void (*Gen2LcdInitDelay)(uint32_t ticks, void *context);
typedef int (*Gen2LcdInitByte)(uint8_t value, void *context);

typedef struct {
    Gen2LcdInitStep spi_prepare;
    Gen2LcdInitStep gpio_prepare;
    Gen2LcdInitPin pin_reset;
    Gen2LcdInitPin pin_set;
    Gen2LcdInitDelay delay;
    Gen2LcdInitByte command;
    Gen2LcdInitByte data;
    void *context;
} Gen2LcdInitBus;

/* Stock LCD initialization command/data and pin order. The callbacks must
 * provide the physical SPI and GPIO drivers; this function does not assume
 * a controller model from its command set. Rotation is stock value 0..3. */
int gen2_lcd_initialize(const Gen2LcdInitBus *bus, uint8_t rotation);

#endif
