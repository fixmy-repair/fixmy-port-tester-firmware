/* Standalone summary page reconstructed from stock show_page(1) / 0xA56C.
 * Stock contact labels and list positions come from 0x150E4 and 0xE3C0/
 * 0xE428. The frame art is local because the bitmap assets are absent. */
#include "summary_page.h"
#include "lcd_draw.h"
#include "lcd_text.h"

#define WHITE 0xffffu
#define BLACK 0x0000u
#define CYAN 0x0b95u
#define GREEN 0x07e0u
#define RED 0xf800u

static int print(const Gen2SummaryPainter *painter, uint16_t x, uint16_t y,
                 const char *value, uint8_t height, uint16_t color)
{
    return painter->text(x, y, value, height, color, WHITE,
                         painter->context);
}

static void count_text(char text[6], uint8_t count, uint8_t total)
{
    text[0] = (char)('0' + count / 10u);
    text[1] = (char)('0' + count % 10u);
    text[2] = '/';
    text[3] = (char)('0' + total / 10u);
    text[4] = (char)('0' + total % 10u);
    text[5] = '\0';
}

static const char *contact_label(uint8_t mode, uint8_t slot)
{
    static const char *const lightning_labels[7] = {
        "LOP", "LOn", "IDO", "PWR", "L1P", "L1n", "ID1"
    };
    static const char *const typec_labels[20] = {
        "R1+", "R1-", " V ", "SBU", "D-", "D+", "CC2", " V ", "T2+", "T2-",
        "R2+", "R2-", " V ", "SBU", "D-", "D+", "CC1", " V ", "T1+", "T1-"
    };
    return mode == GEN2_SUMMARY_LIGHTNING ? lightning_labels[slot] :
           typec_labels[slot];
}

static int frame(const Gen2SummaryPainter *painter, uint16_t x,
                 uint16_t y, uint16_t width, uint16_t height,
                 uint16_t color)
{
    return painter->fill(x, y, width, 2u, color, painter->context) &&
           painter->fill(x, (uint16_t)(y + height - 2u), width, 2u,
                         color, painter->context) &&
           painter->fill(x, y, 2u, height, color, painter->context) &&
           painter->fill((uint16_t)(x + width - 2u), y, 2u, height,
                         color, painter->context);
}

int gen2_summary_page_plan(const Gen2SummaryPainter *painter,
                           const ScanTypeCState *typec,
                           const ScanLightningState *lightning,
                           uint8_t mode)
{
    if (painter == 0 || painter->fill == 0 || painter->text == 0 ||
        mode > GEN2_SUMMARY_LIGHTNING ||
        (mode == GEN2_SUMMARY_TYPEC && typec == 0) ||
        (mode == GEN2_SUMMARY_LIGHTNING && lightning == 0))
        return 0;
    if (!painter->fill(0u, 0u, 240u, 284u, WHITE, painter->context) ||
        !print(painter, 13u, 5u, "FixMY Repairs", 16u, CYAN) ||
        !frame(painter, 8u, 28u, 146u, 138u, GREEN) ||
        !frame(painter, 8u, 170u, 227u, 94u, RED) ||
        !frame(painter, 160u, 28u, 75u, 82u, CYAN) ||
        !print(painter, 13u, 34u, "Normal Pin", 16u, GREEN) ||
        !print(painter, 13u, 176u, "Abnormal Pin", 16u, RED) ||
        !print(painter, 166u, 34u, "Result", 16u, CYAN))
        return 0;
    if (mode == GEN2_SUMMARY_READY)
        return print(painter, 169u, 72u, "READY", 12u, GREEN) &&
               print(painter, 17u, 269u, "Connect a port to test", 12u,
                     BLACK);

    const uint8_t limit = mode == GEN2_SUMMARY_TYPEC ? 20u : 7u;
    const uint8_t *states = mode == GEN2_SUMMARY_TYPEC ?
        typec->states : lightning->states;
    uint8_t faults = 0u;
    for (uint8_t slot = 0u; slot < limit; ++slot)
        if (states[slot] != 0u && states[slot] != 2u)
            ++faults;
    char normal_text[6], fault_text[6];
    count_text(normal_text, (uint8_t)(limit - faults), limit);
    count_text(fault_text, faults, limit);
    if (!print(painter, 13u, 53u, normal_text, 12u, GREEN) ||
        !print(painter, 13u, 192u, fault_text, 12u, RED) ||
        !print(painter, 168u, 72u, faults == 0u ? "GOOD" : "FAIL",
               16u, faults == 0u ? GREEN : RED) ||
        !print(painter, 13u, 269u,
               mode == GEN2_SUMMARY_TYPEC ? "TYPE-C RESULT" :
               "LIGHTNING RESULT", 12u, CYAN))
        return 0;
    uint8_t normal_index = 0u;
    uint8_t fault_index = 0u;
    for (uint8_t slot = 0u; slot < limit; ++slot) {
        const uint8_t normal = states[slot] == 0u || states[slot] == 2u;
        const uint8_t position = normal ? normal_index++ : fault_index++;
        const uint16_t x = normal ?
            (uint16_t)(13u + (position % 5u) * 28u) :
            (uint16_t)(20u + (position % 7u) * 28u);
        const uint16_t y = normal ?
            (uint16_t)(84u + (position / 5u) * 18u) :
            (uint16_t)(205u + (position / 7u) * 18u);
        if (!painter->text(x, y, contact_label(mode, slot), 16u, WHITE,
                           normal ? GREEN : RED, painter->context))
            return 0;
    }
    return 1;
}

typedef struct {
    const Gen2LcdTransport *transport;
    uint8_t rotation;
    uint32_t poll_limit;
} DirectContext;

static int direct_fill(uint16_t x, uint16_t y, uint16_t width,
                       uint16_t height, uint16_t color, void *context)
{
    const DirectContext *direct = (const DirectContext *)context;
    return gen2_lcd_fill_rect(direct->transport, x, y, width, height,
                              color, direct->rotation, direct->poll_limit);
}

static int direct_text(uint16_t x, uint16_t y, const char *value,
                       uint8_t height, uint16_t foreground,
                       uint16_t background, void *context)
{
    const DirectContext *direct = (const DirectContext *)context;
    return gen2_lcd_draw_text(direct->transport, x, y, value, 24u,
                               height, foreground, background, 0u,
                               direct->rotation, direct->poll_limit);
}

int gen2_summary_page_draw(const Gen2LcdTransport *transport,
                           const ScanTypeCState *typec,
                           const ScanLightningState *lightning,
                           uint8_t mode, uint8_t rotation,
                           uint32_t poll_limit)
{
    if (transport == 0 || rotation > 3u || poll_limit == 0u)
        return 0;
    DirectContext context = {transport, rotation, poll_limit};
    const Gen2SummaryPainter painter = {direct_fill, direct_text, &context};
    return gen2_summary_page_plan(&painter, typec, lightning, mode);
}
