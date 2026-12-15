#ifndef GEN2_LCD_TEXT_H
#define GEN2_LCD_TEXT_H

#include "lcd_transport.h"
#include <stdint.h>

/* Stock ASCII fonts are 6x12, 8x16, 12x24, and 16x32. Character codes
 * outside printable ASCII are rejected. transparent=0 fills the background;
 * transparent=1 only draws set glyph pixels, as in stock 0x9E88. */
int gen2_lcd_draw_char(const Gen2LcdTransport *bus,
                       uint16_t x, uint16_t y, uint8_t character,
                       uint8_t height, uint16_t foreground,
                       uint16_t background, uint8_t transparent,
                       uint8_t rotation, uint32_t poll_limit);

int gen2_lcd_draw_text(const Gen2LcdTransport *bus,
                       uint16_t x, uint16_t y, const char *text,
                       uint32_t max_characters, uint8_t height,
                       uint16_t foreground, uint16_t background,
                       uint8_t transparent, uint8_t rotation,
                       uint32_t poll_limit);

/* Four stock-style decimal digits with a point before the last three. */
int gen2_lcd_format_voltage3(char output[6], float volts);
int gen2_lcd_draw_voltage3(const Gen2LcdTransport *bus,
                           uint16_t x, uint16_t y, float volts,
                           uint8_t height, uint16_t foreground,
                           uint16_t background, uint8_t transparent,
                           uint8_t rotation, uint32_t poll_limit);

#endif
