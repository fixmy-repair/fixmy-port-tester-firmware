/* Stock Type-C result layout reconstructed from draw_type_c_result 0xAB6C. */
#include "type_c_page.h"
#include "lcd_draw.h"
#include "lcd_text.h"

#define WHITE 0xffffu
#define CYAN 0x0b95u
#define RED 0xf800u
#define ORANGE 0xfc07u
#define GREEN 0x07e0u
#define GRAY 0x8410u

static const char *const left_labels[10] = {
    "R2+", "R2-", " V ", "SBU", "D-", "D+", "CC1", " V ",
    "T1+", "T1-"
};
static const char *const right_labels[10] = {
    "T2+", "T2-", " V ", "CC2", "D+", "D-", "SBU", " V ",
    "R1-", "R1+"
};

static int fill(const Gen2TypeCPainter *p, uint16_t x, uint16_t y,
                uint16_t width, uint16_t height, uint16_t color)
{
    return p->fill(x, y, width, height, color, p->context);
}

static int text(const Gen2TypeCPainter *p, uint16_t x, uint16_t y,
                const char *value, uint8_t height, uint16_t foreground,
                uint16_t background)
{
    return p->text(x, y, value, height, foreground, background, p->context);
}

static int draw_connector(const Gen2TypeCPainter *p)
{
    /* The stock bitmap occupies (105,35)-(133,274). These primitives keep
     * the same white connector footprint until its bitmap is recovered. */
    if (!fill(p, 105u, 35u, 29u, 240u, WHITE) ||
        !fill(p, 110u, 36u, 19u, 2u, CYAN) ||
        !fill(p, 110u, 272u, 19u, 2u, CYAN) ||
        !fill(p, 107u, 41u, 2u, 226u, CYAN) ||
        !fill(p, 130u, 41u, 2u, 226u, CYAN) ||
        !fill(p, 117u, 47u, 5u, 214u, GRAY))
        return 0;
    for (uint8_t row = 0u; row < 10u; ++row) {
        const uint16_t y = (uint16_t)(68u + (uint16_t)row * 18u);
        if (!fill(p, 114u, y, 2u, 11u, RED) ||
            !fill(p, 123u, y, 2u, 11u, RED))
            return 0;
    }
    return 1;
}

static int draw_battery(const Gen2TypeCPainter *p, uint8_t level)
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
        if (!fill(p, (uint16_t)(33u + (uint16_t)bar * 5u), 10u,
                  4u, 9u, color))
            return 0;
    }
    return 1;
}

static int draw_mark(const Gen2TypeCPainter *p, uint16_t x, uint16_t y,
                     uint8_t bad)
{
    const uint16_t color = bad ? RED : GREEN;
    if (bad)
        return fill(p, x, y, 2u, 2u, color) &&
               fill(p, (uint16_t)(x + 5u), (uint16_t)(y + 5u),
                    2u, 2u, color) &&
               fill(p, (uint16_t)(x + 5u), y, 2u, 2u, color) &&
               fill(p, x, (uint16_t)(y + 5u), 2u, 2u, color);
    return fill(p, x, (uint16_t)(y + 5u), 3u, 2u, color) &&
           fill(p, (uint16_t)(x + 3u), (uint16_t)(y + 7u),
                3u, 2u, color) &&
           fill(p, (uint16_t)(x + 6u), (uint16_t)(y + 3u),
                3u, 2u, color) &&
           fill(p, (uint16_t)(x + 9u), y, 3u, 2u, color);
}

static int draw_result(const Gen2TypeCPainter *p, const ScanTypeCState *scan,
                       uint8_t slot, uint16_t x, uint16_t y,
                       uint16_t mark_x)
{
    const uint8_t state = scan->states[slot];
    const uint8_t bad = state == 1u || state == 3u;
    if (state == 0u) {
        char voltage[6];
        if (!gen2_lcd_format_voltage3(voltage, scan->averages[slot]))
            return 0;
        if (!text(p, x, y, voltage, 16u, WHITE, CYAN))
            return 0;
    } else if (state == 1u || state == 2u) {
        if (!text(p, x, y, " OL ", 16u, WHITE,
                  bad ? RED : CYAN))
            return 0;
    } else if (state == 3u) {
        if (!text(p, x, y, "GND ", 16u, WHITE, RED))
            return 0;
    } else {
        return 0;
    }
    return draw_mark(p, mark_x, (uint16_t)(y + 2u), bad);
}

int gen2_type_c_page_plan(const Gen2TypeCPainter *p,
                          const ScanTypeCState *scan, uint8_t battery_level)
{
    if (p == 0 || p->fill == 0 || p->text == 0 || scan == 0)
        return 0;
    if (!fill(p, 0u, 0u, 240u, 284u, WHITE) ||
        !draw_battery(p, battery_level) ||
        !text(p, 65u, 7u, "Type C Result", 24u, CYAN, WHITE) ||
        !draw_connector(p) ||
        !text(p, 75u, 48u, "GND", 16u, WHITE, ORANGE) ||
        !text(p, 140u, 48u, "GND", 16u, WHITE, ORANGE) ||
        !text(p, 75u, 246u, "GND", 16u, WHITE, ORANGE) ||
        !text(p, 140u, 246u, "GND", 16u, WHITE, ORANGE))
        return 0;

    for (uint8_t row = 0u; row < 10u; ++row) {
        const uint16_t y = (uint16_t)(66u + (uint16_t)row * 18u);
        /* Slot 0-9 is drawn down the left. Slots 19-10 run down the
         * right, matching the stock loop's reverse row calculation. */
        const uint8_t right_slot = (uint8_t)(19u - row);
        if (!text(p, 75u, y, left_labels[row], 16u, WHITE, ORANGE) ||
            !draw_result(p, scan, row, 25u, y, 5u) ||
            !text(p, 140u, y, right_labels[row], 16u, WHITE, ORANGE) ||
            !draw_result(p, scan, right_slot, 175u, y,
                         scan->states[right_slot] == 3u ? 225u : 220u))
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

int gen2_type_c_page_draw(const Gen2LcdTransport *transport,
                          const ScanTypeCState *scan, uint8_t battery_level,
                          uint8_t rotation, uint32_t poll_limit)
{
    if (transport == 0 || rotation > 3u || poll_limit == 0u)
        return 0;
    DirectPainterContext context = {transport, rotation, poll_limit};
    const Gen2TypeCPainter painter = {paint_fill, paint_text, &context};
    return gen2_type_c_page_plan(&painter, scan, battery_level);
}
