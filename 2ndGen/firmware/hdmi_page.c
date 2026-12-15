/* Standalone port of the stock-linked HDMI channel diagnostic layout.
 * No physical HDMI pin-to-scan mapping is assumed here. */
#include "hdmi_page.h"
#include "hdmi_pin_map.h"
#include "lcd_draw.h"
#include "lcd_text.h"

#define WHITE 0xffffu
#define BLACK 0x0000u
#define BLUE 0x0b95u
#define RED 0xf800u
#define AMBER 0xfc07u
#define GRAY 0x8410u

static int write_text(const Gen2HdmiPainter *painter, uint16_t x, uint16_t y,
                      const char *text, uint8_t height, uint16_t color)
{
    return painter->text(x, y, text, height, color, WHITE,
                         painter->context);
}

static int draw_channel(const Gen2HdmiPainter *painter,
                        const ScanTypeCState *scan, uint8_t position,
                        uint16_t x, uint16_t y, uint8_t raw)
{
    const int slot = scan_result_slot(position);
    if (slot < 0)
        return 0;
    const uint8_t state = scan->states[slot];
    char label[4] = {'S', (char)('0' + position / 10u),
                     (char)('0' + position % 10u), '\0'};
    const uint16_t label_color = raw ?
        ((state == 1u || state == 3u) ? RED :
         state == 2u ? BLUE : BLACK) : BLACK;
    if (!write_text(painter, x, y, label, 16u, label_color))
        return 0;
    if (raw || state == 0u) {
        char voltage[6];
        if (!gen2_lcd_format_voltage3(voltage, scan->averages[slot]))
            return write_text(painter, (uint16_t)(x + 32u), y,
                              "ERR", 16u, RED);
        return write_text(painter, (uint16_t)(x + 32u), y,
                          voltage, 16u, BLUE);
    }
    if (state == 1u || state == 2u)
        return write_text(painter, (uint16_t)(x + 32u), y,
                          "OL", 16u, state == 1u ? RED : BLUE);
    if (state == 3u)
        return write_text(painter, (uint16_t)(x + 32u), y,
                          "GND", 16u, RED);
    return write_text(painter, (uint16_t)(x + 32u), y,
                      "ERR", 16u, RED);
}

int gen2_hdmi_page_plan(const Gen2HdmiPainter *painter,
                        const ScanTypeCState *scan, uint8_t raw)
{
    if (painter == 0 || painter->fill == 0 || painter->text == 0 || scan == 0)
        return 0;
    if (!painter->fill(0u, 0u, 240u, 284u, WHITE, painter->context) ||
        !write_text(painter, 67u, 7u,
                    raw ? "HDMI RAW" : "HDMI PROBE", 16u, BLUE) ||
        !write_text(painter, 13u, 29u,
                    raw ? "5-SAMPLE AVERAGE" : "SCAN RESULTS",
                    12u, BLACK))
        return 0;
    for (uint8_t row = 0u; row < 10u; ++row) {
        const uint16_t y = (uint16_t)(52u + (uint16_t)row * 18u);
        if (!draw_channel(painter, scan, (uint8_t)(row + 1u),
                          7u, y, raw) ||
            !draw_channel(painter, scan, (uint8_t)(row + 11u),
                          125u, y, raw))
            return 0;
    }
    return write_text(painter, 12u, 250u, "BTN2 RETEST", 12u, BLUE) &&
           write_text(painter, 12u, 265u, "PIN MAP PENDING", 12u, RED);
}

static const char *const left_signals[9] = {
    "CKS", "CK-", "CEC", "UTIL", "SCL", "SDA", "GND",
    "+5V", "HPD"
};

static const char *const right_signals[10] = {
    "D2+", "D2S", "D2-", "D1+", "D1S", "D1-", "D0+",
    "D0S", "D0-", "CK+"
};

static int pin_result(const Gen2HdmiPainter *painter,
                      const ScanTypeCState *scan, uint8_t pin,
                      const char *signal, uint16_t label_x,
                      uint16_t result_x, uint16_t y)
{
    const uint8_t confidence = gen2_hdmi_map_confidence(pin);
    const uint8_t position = gen2_hdmi_scan_position(pin);
    const uint16_t label_color = confidence == GEN2_HDMI_OBSERVED ? BLACK :
                                 confidence == GEN2_HDMI_INFERRED ? AMBER : RED;
    if (!write_text(painter, label_x, y, signal, 16u, label_color))
        return 0;
    if (position == 0u)
        return write_text(painter, result_x, y, "?", 16u, RED);
    const int slot = scan_result_slot(position);
    if (slot < 0)
        return 0;
    const uint8_t state = scan->states[slot];
    if (state == 0u) {
        char voltage[6];
        if (!gen2_lcd_format_voltage3(voltage, scan->averages[slot]))
            return write_text(painter, result_x, y, "ERR", 16u, RED);
        return write_text(painter, result_x, y, voltage, 16u, BLUE);
    }
    if (state == 1u || state == 2u)
        return write_text(painter, result_x, y, "OL", 16u,
                          state == 1u ? RED : BLUE);
    if (state == 3u)
        return write_text(painter, result_x, y, "GND", 16u, RED);
    return write_text(painter, result_x, y, "ERR", 16u, RED);
}

static int draw_connector(const Gen2HdmiPainter *painter)
{
    void *context = painter->context;
    if (!painter->fill(100u, 47u, 40u, 179u, GRAY, context) ||
        !painter->fill(102u, 49u, 36u, 175u, WHITE, context) ||
        !painter->fill(119u, 56u, 3u, 161u, GRAY, context))
        return 0;
    for (uint8_t row = 0u; row < 10u; ++row) {
        const uint16_t y = (uint16_t)(55u + row * 18u);
        char right_number[3] = {(char)('0' + (row + 1u) / 10u),
                                (char)('0' + (row + 1u) % 10u), '\0'};
        if (!write_text(painter, 124u, y, right_number, 12u, BLACK))
            return 0;
        if (row < 9u) {
            const uint8_t left_pin = (uint8_t)(row + 11u);
            char left_number[3] = {(char)('0' + left_pin / 10u),
                                   (char)('0' + left_pin % 10u), '\0'};
            if (!write_text(painter, 104u, y, left_number, 12u, BLACK))
                return 0;
        }
    }
    return 1;
}

int gen2_hdmi_pin_page_plan(const Gen2HdmiPainter *painter,
                            const ScanTypeCState *scan)
{
    if (painter == 0 || painter->fill == 0 || painter->text == 0 || scan == 0)
        return 0;
    if (!painter->fill(0u, 0u, 240u, 284u, WHITE, painter->context) ||
        !write_text(painter, 66u, 7u, "HDMI 19Pin", 16u, BLUE) ||
        !write_text(painter, 35u, 28u, "PROVISIONAL PIN MAP", 12u, RED) ||
        !draw_connector(painter))
        return 0;
    for (uint8_t row = 0u; row < 10u; ++row) {
        const uint16_t y = (uint16_t)(52u + row * 18u);
        if (row < 9u &&
            !pin_result(painter, scan, (uint8_t)(row + 11u),
                        left_signals[row], 64u, 16u, y))
            return 0;
        if (!pin_result(painter, scan, (uint8_t)(row + 1u),
                        right_signals[row], 144u, 184u, y))
            return 0;
    }
    return write_text(painter, 13u, 246u, "LOGO TOWARD SCREEN", 12u, BLUE) &&
           write_text(painter, 13u, 263u, "PINS 9-10: VERIFY", 12u, RED);
}

typedef struct {
    const Gen2LcdTransport *transport;
    uint8_t rotation;
    uint32_t poll_limit;
} DirectPainterContext;

static int paint_fill(uint16_t x, uint16_t y,
                      uint16_t width, uint16_t height, uint16_t color,
                      void *context)
{
    const DirectPainterContext *direct = (const DirectPainterContext *)context;
    return gen2_lcd_fill_rect(direct->transport, x, y, width, height,
                              color, direct->rotation, direct->poll_limit);
}

static int paint_text(uint16_t x, uint16_t y, const char *text,
                      uint8_t height, uint16_t foreground,
                      uint16_t background, void *context)
{
    const DirectPainterContext *direct = (const DirectPainterContext *)context;
    return gen2_lcd_draw_text(direct->transport, x, y, text, 24u,
                               height, foreground, background, 0u,
                               direct->rotation, direct->poll_limit);
}

int gen2_hdmi_page_draw(const Gen2LcdTransport *transport,
                        const ScanTypeCState *scan, uint8_t raw,
                        uint8_t rotation, uint32_t poll_limit)
{
    if (transport == 0 || rotation > 3u || poll_limit == 0u)
        return 0;
    DirectPainterContext context = {transport, rotation, poll_limit};
    const Gen2HdmiPainter painter = {paint_fill, paint_text, &context};
    return gen2_hdmi_page_plan(&painter, scan, raw);
}

int gen2_hdmi_pin_page_draw(const Gen2LcdTransport *transport,
                            const ScanTypeCState *scan,
                            uint8_t rotation, uint32_t poll_limit)
{
    if (transport == 0 || rotation > 3u || poll_limit == 0u)
        return 0;
    DirectPainterContext context = {transport, rotation, poll_limit};
    const Gen2HdmiPainter painter = {paint_fill, paint_text, &context};
    return gen2_hdmi_pin_page_plan(&painter, scan);
}
