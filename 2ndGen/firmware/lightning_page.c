/* Stock Lightning Result layout from draw_lightning_result 0xA32C. */
#include "lightning_page.h"
#include "lcd_draw.h"
#include "lcd_text.h"

#define WHITE 0xffffu
#define CYAN 0x0b95u
#define RED 0xf800u
#define GREEN 0x07e0u
#define ORANGE 0xfc07u
#define GRAY 0x8410u

static const char *const labels[7] = {
    "LOP", "LOn", "IDO", "PWR", "L1P", "L1n", "ID1"
};

static int fill(const Gen2LightningPainter *p, uint16_t x, uint16_t y,
                uint16_t width, uint16_t height, uint16_t color)
{
    return p->fill(x, y, width, height, color, p->context);
}

static int text(const Gen2LightningPainter *p, uint16_t x, uint16_t y,
                const char *value, uint8_t height, uint16_t foreground,
                uint16_t background)
{
    return p->text(x, y, value, height, foreground, background, p->context);
}

static int draw_art(const Gen2LightningPainter *p)
{
    /* The stock 84x205 bitmap is stored outside the supplied updater BIN.
     * Keep its footprint with local shapes so the page is self-contained. */
    if (!fill(p, 70u, 50u, 84u, 205u, WHITE) ||
        !fill(p, 77u, 52u, 70u, 2u, GRAY) ||
        !fill(p, 77u, 251u, 70u, 2u, GRAY) ||
        !fill(p, 76u, 54u, 2u, 197u, GRAY) ||
        !fill(p, 146u, 54u, 2u, 197u, GRAY))
        return 0;
    for (uint8_t row = 0u; row < 8u; ++row) {
        if (!fill(p, 129u, (uint16_t)(62u + row * 24u),
                  13u, 5u, GRAY))
            return 0;
    }
    return 1;
}

static int draw_battery(const Gen2LightningPainter *p, uint8_t level)
{
    if (level > 4u)
        return 1;
    if (!fill(p, 30u, 7u, 25u, 15u, GREEN) ||
        !fill(p, 32u, 9u, 21u, 11u, WHITE))
        return 0;
    if (level == 4u)
        return 1;
    const uint16_t color = level == 0u ? RED :
                           level == 1u ? ORANGE : GREEN;
    for (uint8_t bar = 0u; bar <= level; ++bar) {
        if (!fill(p, (uint16_t)(33u + bar * 5u), 10u, 4u, 9u, color))
            return 0;
    }
    return 1;
}

static int draw_mark(const Gen2LightningPainter *p, uint16_t y,
                     uint8_t bad)
{
    const uint16_t color = bad ? RED : GREEN;
    if (bad)
        return fill(p, 202u, y, 2u, 2u, color) &&
               fill(p, 207u, (uint16_t)(y + 5u), 2u, 2u, color) &&
               fill(p, 207u, y, 2u, 2u, color) &&
               fill(p, 202u, (uint16_t)(y + 5u), 2u, 2u, color);
    return fill(p, 201u, (uint16_t)(y + 5u), 3u, 2u, color) &&
           fill(p, 204u, (uint16_t)(y + 7u), 3u, 2u, color) &&
           fill(p, 207u, (uint16_t)(y + 3u), 3u, 2u, color) &&
           fill(p, 210u, y, 3u, 2u, color);
}

int gen2_lightning_page_plan(const Gen2LightningPainter *p,
                             const ScanLightningState *scan,
                             uint8_t battery_level)
{
    if (p == 0 || p->fill == 0 || p->text == 0 || scan == 0)
        return 0;
    if (!fill(p, 0u, 0u, 240u, 284u, WHITE) ||
        !draw_battery(p, battery_level) ||
        !text(p, 65u, 12u, "Lightning Result", 16u, CYAN, WHITE) ||
        !draw_art(p) ||
        !text(p, 20u, 53u, "GND", 24u, CYAN, WHITE) ||
        !text(p, 160u, 55u, "GND", 16u, CYAN, WHITE))
        return 0;
    for (uint8_t slot = 0u; slot < 7u; ++slot) {
        const uint16_t label_y = (uint16_t)(78u + slot * 25u);
        const uint16_t value_y = (uint16_t)(label_y + 2u);
        const uint8_t state = scan->states[slot];
        if (!text(p, 20u, label_y, labels[slot], 24u, CYAN, WHITE))
            return 0;
        if (state == 0u || state == 3u) {
            char voltage[6];
            if (!gen2_lcd_format_voltage3(voltage, scan->averages[slot]) ||
                !text(p, 160u, value_y, voltage, 16u, WHITE,
                      state == 3u ? RED : CYAN))
                return 0;
        } else if (state == 1u || state == 2u) {
            if (!text(p, 160u, value_y, " OL ", 16u, WHITE,
                      state == 1u ? RED : CYAN))
                return 0;
        } else {
            return 0;
        }
        if (!draw_mark(p, (uint16_t)(value_y + 2u),
                       state == 1u || state == 3u))
            return 0;
    }
    return 1;
}

typedef struct {
    const Gen2LcdTransport *transport;
    uint8_t rotation;
    uint32_t poll_limit;
} DirectPainterContext;

static int paint_fill(uint16_t x, uint16_t y, uint16_t width,
                      uint16_t height, uint16_t color, void *context)
{
    const DirectPainterContext *direct = (const DirectPainterContext *)context;
    return gen2_lcd_fill_rect(direct->transport, x, y, width, height,
                              color, direct->rotation, direct->poll_limit);
}

static int paint_text(uint16_t x, uint16_t y, const char *value,
                      uint8_t height, uint16_t foreground,
                      uint16_t background, void *context)
{
    const DirectPainterContext *direct = (const DirectPainterContext *)context;
    return gen2_lcd_draw_text(direct->transport, x, y, value, 24u,
                               height, foreground, background, 0u,
                               direct->rotation, direct->poll_limit);
}

int gen2_lightning_page_draw(const Gen2LcdTransport *transport,
                             const ScanLightningState *scan,
                             uint8_t battery_level, uint8_t rotation,
                             uint32_t poll_limit)
{
    if (transport == 0 || rotation > 3u || poll_limit == 0u)
        return 0;
    DirectPainterContext context = {transport, rotation, poll_limit};
    const Gen2LightningPainter painter = {paint_fill, paint_text, &context};
    return gen2_lightning_page_plan(&painter, scan, battery_level);
}
