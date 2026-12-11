/* Reconstructed from application routines 0x15868-0x15C90 and 0x164EC-0x1652C.
 * These commands are observed in the supplied image; the panel IC is unknown.
 * The original ignores SPI_Trans status, so this module does too. */

#include "ycs_lcd.h"

#include "hc32_ll_gpio.h"
#include "hc32_ll_spi.h"
#include "hc32_ll_utility.h"
#include "ycs_fonts.inc"

typedef struct {
    uint8_t command;
    uint8_t count;
    uint8_t data[8];
} lcd_init_step_t;

static uint8_t current_rotation;

static void send_byte(uint8_t value)
{
    (void)SPI_Trans(CM_SPI3, &value, 1U, 0x20000000U);
}

static void send_command(uint8_t command)
{
    GPIO_ResetPins(GPIO_PORT_B, GPIO_PIN_08);
    send_byte(command);
    GPIO_SetPins(GPIO_PORT_B, GPIO_PIN_08);
}

static void send_word(uint16_t value)
{
    send_byte((uint8_t)(value >> 8));
    send_byte((uint8_t)value);
}

static const lcd_init_step_t init_steps[] = {
    {0xFD, 2, {0x06, 0x08}},
    {0x38, 1, {0x01}},
    {0x61, 2, {0x07, 0x04}},
    {0x62, 3, {0x00, 0x44, 0x45}},
    {0x63, 4, {0x41, 0x07, 0x12, 0x12}},
    {0x64, 1, {0x37}},
    {0x65, 3, {0x09, 0x10, 0x21}},
    {0x66, 3, {0x09, 0x10, 0x21}},
    {0x67, 2, {0x20, 0x40}},
    {0x68, 4, {0x90, 0x4C, 0x7C, 0x66}},
    {0xB1, 3, {0x0F, 0x02, 0x01}},
    {0xB4, 1, {0x01}},
    {0xB5, 4, {0x02, 0x02, 0x0A, 0x14}},
    {0xB6, 5, {0x04, 0x01, 0x9F, 0x00, 0x02}},
    {0xDF, 1, {0x11}},
    {0xE2, 6, {0x22, 0x22, 0x21, 0x35, 0x36, 0x3F}},
    {0xE5, 6, {0x3F, 0x35, 0x34, 0x21, 0x22, 0x22}},
    {0xE1, 2, {0x35, 0x75}},
    {0xE4, 2, {0x74, 0x35}},
    {0xE0, 8, {0x06, 0x05, 0x0B, 0x12, 0x10, 0x10, 0x10, 0x15}},
    {0xE3, 8, {0x15, 0x10, 0x11, 0x0E, 0x12, 0x0D, 0x06, 0x06}},
    {0xE6, 2, {0x00, 0xFF}},
    {0xE7, 6, {0x01, 0x04, 0x03, 0x03, 0x00, 0x12}},
    {0xE8, 3, {0x00, 0x70, 0x00}},
    {0xEC, 1, {0x52}},
    {0xF1, 3, {0x01, 0x01, 0x02}},
    {0xF6, 4, {0x09, 0x10, 0x00, 0x00}},
    {0xFD, 2, {0xFA, 0xFC}},
    {0x3A, 1, {0x05}}, /* RGB565 */
    {0x35, 1, {0x01}},
};

void ycs_lcd_set_rotation(uint8_t rotation)
{
    send_command(0x36);
    if (rotation <= 1U) {
        send_byte(rotation == 0U ? 0x08U : 0xC8U);
    }
    current_rotation = rotation;
    send_command(0x21);
}

void ycs_lcd_set_window(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1)
{
    if (current_rotation == 1U) {
        y0 = (uint16_t)(y0 + 36U);
        y1 = (uint16_t)(y1 + 36U);
    }
    send_command(0x2A);
    send_word(x0);
    send_word(x1);
    send_command(0x2B);
    send_word(y0);
    send_word(y1);
    send_command(0x2C);
}

void ycs_lcd_fill_rect(uint16_t x, uint16_t y, uint16_t width,
                       uint16_t height, uint16_t rgb565)
{
    if (width == 0U || height == 0U) {
        return;
    }
    ycs_lcd_set_window(x, y, (uint16_t)(x + width - 1U),
                       (uint16_t)(y + height - 1U));
    for (uint32_t i = 0U; i < (uint32_t)width * height; ++i) {
        send_word(rgb565);
    }
}

void ycs_lcd_clear(uint16_t rgb565)
{
    ycs_lcd_fill_rect(0U, 0U, YCS_LCD_WIDTH, YCS_LCD_HEIGHT, rgb565);
}

void ycs_lcd_draw_menu_arrows(uint16_t center_y)
{
    /* FUN_15EDA at 0x1AA88 draws inclusive vertical lines for each column. */
    for (uint16_t column = 0U; column < 15U; ++column) {
        ycs_lcd_fill_rect((uint16_t)(30U - column),
                          (uint16_t)(center_y - column), 1U,
                          (uint16_t)(column * 2U + 1U), 0xFFFFU);
    }
    for (uint16_t column = 0U; column < 16U; ++column) {
        ycs_lcd_fill_rect((uint16_t)(210U + column),
                          (uint16_t)(center_y - column), 1U,
                          (uint16_t)(column * 2U + 1U), 0xFFFFU);
    }
}

void ycs_lcd_draw_back_arrows(uint16_t center_y)
{
    /* Back selection at 0x1A948 uses FUN_15EDA with six columns per side. */
    for (uint16_t column = 0U; column < 6U; ++column) {
        uint16_t top = (uint16_t)(center_y - column);
        uint16_t height = (uint16_t)(column * 2U + 1U);
        ycs_lcd_fill_rect((uint16_t)(65U - column), top,
                          1U, height, 0xFFFFU);
        ycs_lcd_fill_rect((uint16_t)(175U + column), top,
                          1U, height, 0xFFFFU);
    }
}

void ycs_lcd_blit_rgb565(uint16_t x, uint16_t y, uint16_t width,
                         uint16_t height, const uint8_t *pixels)
{
    if (width == 0U || height == 0U || pixels == 0) {
        return;
    }
    ycs_lcd_set_window(x, y, (uint16_t)(x + width - 1U),
                       (uint16_t)(y + height - 1U));
    for (uint32_t i = 0U; i < (uint32_t)width * height * 2U; ++i) {
        send_byte(pixels[i]);
    }
}

static void draw_bitmap(uint16_t x, uint16_t y, const uint8_t *bitmap,
                        uint8_t width, uint8_t height, uint16_t foreground,
                        uint16_t background)
{
    uint8_t stride = (uint8_t)((width + 7U) / 8U);
    ycs_lcd_set_window(x, y, (uint16_t)(x + width - 1U),
                       (uint16_t)(y + height - 1U));
    for (uint8_t row = 0U; row < height; ++row) {
        for (uint8_t column = 0U; column < width; ++column) {
            uint8_t bits = bitmap[(uint32_t)row * stride + column / 8U];
            send_word((bits & (uint8_t)(0x80U >> (column % 8U))) != 0U
                          ? foreground : background);
        }
    }
}

void ycs_lcd_draw_char(uint16_t x, uint16_t y, uint8_t character,
                       uint8_t height, uint16_t foreground, uint16_t background)
{
    const uint8_t *table;
    uint8_t width;
    uint8_t stride;
    uint8_t first = 0x20U;
    if (height == 12U) {
        table = font_6x12;
        width = 6U;
    } else if (height == 24U) {
        table = font_12x24;
        width = 12U;
    } else if (height == 48U) {
        table = font_24x48;
        width = 24U;
        first = 0x2EU;
    } else {
        table = font_8x16;
        width = 8U;
        height = 16U;
    }
    if (character < first || (uint16_t)character >= (uint16_t)first + 95U) {
        return;
    }
    stride = (uint8_t)((width + 7U) / 8U);
    draw_bitmap(x, y, table + (uint32_t)(character - first) * stride * height,
                width, height, foreground, background);
}

void ycs_lcd_draw_text(uint16_t x, uint16_t y, const char *text,
                       uint8_t height, uint16_t foreground, uint16_t background)
{
    uint8_t glyph_height =
        (height == 12U || height == 16U || height == 24U || height == 48U)
            ? height : 16U;
    uint8_t width = (uint8_t)(glyph_height / 2U);
    while (*text != '\0') {
        ycs_lcd_draw_char(x, y, (uint8_t)*text, glyph_height,
                          foreground, background);
        x = (uint16_t)(x + width);
        ++text;
    }
}

void ycs_lcd_draw_han(uint16_t x, uint16_t y, uint8_t first, uint8_t second,
                      uint8_t height, uint16_t foreground, uint16_t background)
{
    const uint8_t *table = height == 24U ? han_24x24 : han_16x16;
    uint8_t size = height == 24U ? 24U : 16U;
    uint8_t count = height == 24U ? 54U : 70U;
    uint8_t record = (uint8_t)(2U + (size * size) / 8U);
    for (uint8_t i = 0U; i < count; ++i) {
        const uint8_t *glyph = table + (uint32_t)i * record;
        if (glyph[0] == first && glyph[1] == second) {
            draw_bitmap(x, y, glyph + 2U, size, size, foreground, background);
            return;
        }
    }
}

uint16_t ycs_lcd_gbk_width(const uint8_t *text, uint8_t height)
{
    uint16_t width = 0U;
    uint8_t glyph_height = height == 24U ? 24U : 16U;
    if (text == 0) {
        return 0U;
    }
    while (*text != 0U) {
        if (*text >= 0x80U && text[1] != 0U) {
            width = (uint16_t)(width + glyph_height);
            text += 2;
        } else {
            width = (uint16_t)(width + glyph_height / 2U);
            ++text;
        }
    }
    return width;
}

void ycs_lcd_draw_gbk(uint16_t x, uint16_t y, const uint8_t *text,
                      uint8_t height, uint16_t foreground, uint16_t background)
{
    uint8_t glyph_height = height == 24U ? 24U : 16U;
    if (text == 0) {
        return;
    }
    while (*text != 0U) {
        if (*text >= 0x80U && text[1] != 0U) {
            ycs_lcd_draw_han(x, y, text[0], text[1], glyph_height,
                             foreground, background);
            x = (uint16_t)(x + glyph_height);
            text += 2;
        } else {
            ycs_lcd_draw_char(x, y, *text, glyph_height,
                              foreground, background);
            x = (uint16_t)(x + glyph_height / 2U);
            ++text;
        }
    }
}

void ycs_lcd_init(void)
{
    stc_gpio_init_t config;
    (void)GPIO_StructInit(&config);
    config.u16PinState = PIN_STAT_RST;
    config.u16PinDir = PIN_DIR_OUT;
    (void)GPIO_Init(GPIO_PORT_H, GPIO_PIN_02, &config);
    (void)GPIO_Init(GPIO_PORT_B, GPIO_PIN_08 | GPIO_PIN_09, &config);

    GPIO_SetPins(GPIO_PORT_B, GPIO_PIN_09);
    DDL_DelayMS(10U);
    GPIO_ResetPins(GPIO_PORT_B, GPIO_PIN_09);
    DDL_DelayMS(200U);
    GPIO_SetPins(GPIO_PORT_B, GPIO_PIN_09);
    DDL_DelayMS(120U);

    for (uint32_t step = 0U; step < sizeof(init_steps) / sizeof(init_steps[0]); ++step) {
        send_command(init_steps[step].command);
        for (uint8_t i = 0U; i < init_steps[step].count; ++i) {
            send_byte(init_steps[step].data[i]);
        }
    }

    send_command(0x36); /* This command also precedes set_lcd_rotation in the image. */
    ycs_lcd_set_rotation(0U);
    send_command(0x21);
    send_command(0x11);
    DDL_DelayMS(200U);
    ycs_lcd_clear(0U);
    send_command(0x29);
    DDL_DelayMS(10U);
    GPIO_SetPins(GPIO_PORT_H, GPIO_PIN_02);
}
