/* Stock window routine 0x9824 and solid rectangle routine 0x9A40. */
#include "lcd_draw.h"

#define CANVAS_WIDTH 240u
#define CANVAS_HEIGHT 284u
#define CHUNK_PIXELS 32u

static int coordinate(const Gen2LcdTransport *bus, uint16_t value,
                      uint32_t poll_limit)
{
    return gen2_lcd_data(bus, (uint8_t)(value >> 8), poll_limit) &&
           gen2_lcd_data(bus, (uint8_t)value, poll_limit);
}

int gen2_lcd_window(const Gen2LcdTransport *bus,
                    uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1,
                    uint8_t rotation, uint32_t poll_limit)
{
    if (bus == 0 || rotation > 3u || x1 < x0 || y1 < y0 ||
        x1 >= CANVAS_WIDTH || y1 >= CANVAS_HEIGHT || poll_limit == 0u)
        return 0;
    const uint16_t x_shift = rotation >= 2u ? 20u : 0u;
    const uint16_t y_shift = rotation == 1u ? 36u : 0u;
    return gen2_lcd_command(bus, 0x2au, poll_limit) &&
           coordinate(bus, (uint16_t)(x0 + x_shift), poll_limit) &&
           coordinate(bus, (uint16_t)(x1 + x_shift), poll_limit) &&
           gen2_lcd_command(bus, 0x2bu, poll_limit) &&
           coordinate(bus, (uint16_t)(y0 + y_shift), poll_limit) &&
           coordinate(bus, (uint16_t)(y1 + y_shift), poll_limit) &&
           gen2_lcd_command(bus, 0x2cu, poll_limit);
}

int gen2_lcd_fill_rect(const Gen2LcdTransport *bus,
                       uint16_t x, uint16_t y, uint16_t width,
                       uint16_t height, uint16_t rgb565,
                       uint8_t rotation, uint32_t poll_limit)
{
    if (bus == 0 || bus->pin_set == 0 || bus->pin_reset == 0 ||
        width == 0u || height == 0u || x >= CANVAS_WIDTH ||
        y >= CANVAS_HEIGHT || width > CANVAS_WIDTH - x ||
        height > CANVAS_HEIGHT - y)
        return 0;
    const uint16_t x1 = (uint16_t)(x + width - 1u);
    const uint16_t y1 = (uint16_t)(y + height - 1u);
    if (!gen2_lcd_window(bus, x, y, x1, y1, rotation, poll_limit))
        return 0;

    uint8_t chunk[CHUNK_PIXELS * 2u];
    for (uint32_t index = 0u; index < sizeof(chunk); index += 2u) {
        chunk[index] = (uint8_t)(rgb565 >> 8);
        chunk[index + 1u] = (uint8_t)rgb565;
    }
    uint32_t remaining = (uint32_t)width * height;
    bus->pin_set(1u, 0x20u, bus->context);
    while (remaining != 0u) {
        const uint32_t count = remaining > CHUNK_PIXELS ?
            CHUNK_PIXELS : remaining;
        if (!gen2_lcd_stream(bus, chunk, count * 2u, poll_limit)) {
            bus->pin_reset(1u, 0x20u, bus->context);
            return 0;
        }
        remaining -= count;
    }
    bus->pin_reset(1u, 0x20u, bus->context);
    return 1;
}
