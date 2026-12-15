/* Standalone summary page reconstructed from stock show_page(1) / 0xA56C.
 * The artwork is local, while its per-contact verdicts use stock states. */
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

static void count_text(char text[10], const char *prefix, uint8_t count)
{
    unsigned index = 0u;
    while (prefix[index] != '\0') {
        text[index] = prefix[index];
        ++index;
    }
    text[index++] = ' ';
    text[index++] = (char)('0' + count / 10u);
    text[index++] = (char)('0' + count % 10u);
    text[index] = '\0';
}

static void contact_label(char text[4], uint8_t mode, uint8_t slot)
{
    static const char *const lightning_labels[7] = {
        "LOP", "LOn", "IDO", "PWR", "L1P", "L1n", "ID1"
    };
    if (mode == GEN2_SUMMARY_LIGHTNING) {
        const char *source = lightning_labels[slot];
        text[0] = source[0];
        text[1] = source[1];
        text[2] = source[2];
        text[3] = '\0';
        return;
    }
    const uint8_t contact = slot < 10u ? (uint8_t)(11u - slot) :
                            (uint8_t)(21u - slot);
    text[0] = slot < 10u ? 'A' : 'B';
    text[1] = (char)('0' + contact / 10u);
    text[2] = (char)('0' + contact % 10u);
    text[3] = '\0';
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
        !print(painter, 29u, 8u, "FixMY Repairs", 24u, CYAN) ||
        !print(painter, 46u, 42u, "RESULT SUMMARY", 16u, BLACK))
        return 0;
    if (mode == GEN2_SUMMARY_READY)
        return print(painter, 84u, 104u, "READY", 24u, GREEN) &&
               print(painter, 44u, 157u, "Connect a port", 16u, BLACK) &&
               print(painter, 39u, 184u, "Press test to scan", 16u, BLACK);

    const uint8_t limit = mode == GEN2_SUMMARY_TYPEC ? 20u : 7u;
    const uint8_t *states = mode == GEN2_SUMMARY_TYPEC ?
        typec->states : lightning->states;
    uint8_t faults = 0u;
    for (uint8_t slot = 0u; slot < limit; ++slot)
        if (states[slot] != 0u && states[slot] != 2u)
            ++faults;
    char normal_text[10], fault_text[10];
    count_text(normal_text, "NORMAL", (uint8_t)(limit - faults));
    count_text(fault_text, "FAULT", faults);
    if (!print(painter, 70u, 62u,
               mode == GEN2_SUMMARY_TYPEC ? "TYPE-C" : "LIGHTNING",
               16u, CYAN) ||
        !print(painter, 28u, 84u, normal_text, 16u, GREEN) ||
        !print(painter, 28u, 106u, fault_text, 16u, RED) ||
        !print(painter, 28u, 129u,
               faults == 0u ? "GOOD" : "CHECK PINS", 16u,
               faults == 0u ? GREEN : RED) ||
        !print(painter, 20u, 148u, "FAULT CONTACTS", 12u, BLACK))
        return 0;
    if (faults == 0u)
        return print(painter, 20u, 164u, "NONE", 12u, GREEN);
    uint8_t shown = 0u;
    for (uint8_t slot = 0u; slot < limit; ++slot) {
        if (states[slot] == 0u || states[slot] == 2u)
            continue;
        char label[4];
        contact_label(label, mode, slot);
        const uint16_t x = shown < 10u ? 20u : 127u;
        const uint16_t y = (uint16_t)(164u + (shown % 10u) * 12u);
        if (!print(painter, x, y, label, 12u, RED))
            return 0;
        ++shown;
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
