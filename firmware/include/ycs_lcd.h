#ifndef YCS_LCD_H
#define YCS_LCD_H

#include <stdint.h>

#define YCS_LCD_WIDTH 240U
#define YCS_LCD_HEIGHT 284U

/* SPI3 and its PB5/PB6/PB7 pins must be configured before this call. */
void ycs_lcd_init(void);
void ycs_lcd_set_rotation(uint8_t rotation);
void ycs_lcd_set_window(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1);
void ycs_lcd_fill_rect(uint16_t x, uint16_t y, uint16_t width,
                       uint16_t height, uint16_t rgb565);
void ycs_lcd_clear(uint16_t rgb565);
/* Original menu selection triangles: centers at x=30 and x=210. */
void ycs_lcd_draw_menu_arrows(uint16_t center_y);
void ycs_lcd_draw_back_arrows(uint16_t center_y);
/* Image bytes use the panel's high-byte-first RGB565 stream format. */
void ycs_lcd_blit_rgb565(uint16_t x, uint16_t y, uint16_t width,
                         uint16_t height, const uint8_t *pixels);
/* Sizes 12, 16, 24, and 48 select the original ASCII bitmap fonts. */
void ycs_lcd_draw_char(uint16_t x, uint16_t y, uint8_t character,
                       uint8_t height, uint16_t foreground, uint16_t background);
void ycs_lcd_draw_text(uint16_t x, uint16_t y, const char *text,
                       uint8_t height, uint16_t foreground, uint16_t background);
/* Draw mixed ASCII and original GBK glyph keys at 16 or 24 pixels high. */
uint16_t ycs_lcd_gbk_width(const uint8_t *text, uint8_t height);
void ycs_lcd_draw_gbk(uint16_t x, uint16_t y, const uint8_t *text,
                      uint8_t height, uint16_t foreground, uint16_t background);
/* Glyph keys are the two original encoded bytes, not Unicode code points. */
void ycs_lcd_draw_han(uint16_t x, uint16_t y, uint8_t first, uint8_t second,
                      uint8_t height, uint16_t foreground, uint16_t background);

#endif
