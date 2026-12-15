#ifndef GEN2_LCD_DRAW_H
#define GEN2_LCD_DRAW_H

#include "lcd_transport.h"
#include <stdint.h>

/* Logical stock canvas is 240 by 284. End coordinates are inclusive. The
 * rotation byte selects the same address offset used by stock 0x9824. */
int gen2_lcd_window(const Gen2LcdTransport *bus,
                    uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1,
                    uint8_t rotation, uint32_t poll_limit);

/* Rectangle coordinates are half-open, as in stock 0x9A40. Pixel values are
 * RGB565 in high-byte, low-byte transfer order. */
int gen2_lcd_fill_rect(const Gen2LcdTransport *bus,
                       uint16_t x, uint16_t y, uint16_t width,
                       uint16_t height, uint16_t rgb565,
                       uint8_t rotation, uint32_t poll_limit);

#endif
