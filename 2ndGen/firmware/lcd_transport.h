#ifndef GEN2_LCD_TRANSPORT_H
#define GEN2_LCD_TRANSPORT_H

#include <stdint.h>

typedef uint32_t (*Gen2LcdRead32)(uint32_t address, void *context);
typedef void (*Gen2LcdWrite32)(uint32_t address, uint32_t value,
                               void *context);
typedef void (*Gen2LcdPin)(uint8_t port, uint16_t mask, void *context);
typedef void (*Gen2LcdSettle)(void *context);

typedef struct {
    Gen2LcdRead32 read32;
    Gen2LcdWrite32 write32;
    Gen2LcdPin pin_set;
    Gen2LcdPin pin_reset;
    Gen2LcdSettle settle;
    void *context;
} Gen2LcdTransport;

/* Stock SPI3 base 0x40020000, TX-ready status bit 5. All operations have a
 * bounded poll and return zero on a timeout. No byte is sent after timeout. */
int gen2_lcd_spi_byte(const Gen2LcdTransport *bus, uint8_t value,
                      uint32_t poll_limit);
int gen2_lcd_command(const Gen2LcdTransport *bus, uint8_t value,
                     uint32_t poll_limit);
int gen2_lcd_data(const Gen2LcdTransport *bus, uint8_t value,
                  uint32_t poll_limit);

/* Used while the caller holds PB5 chip-select for a pixel stream. */
int gen2_lcd_stream(const Gen2LcdTransport *bus, const uint8_t *bytes,
                    uint32_t length, uint32_t poll_limit);

Gen2LcdTransport gen2_lcd_direct_transport(void);

#endif
