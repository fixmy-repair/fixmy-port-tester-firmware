#include "ycs_connectors.h"
#include "ycs_battery.h"
#include "ycs_lcd.h"
#include "ycs_signal_select.h"
#include "ycs_result_thresholds.h"
#include "ycs_connector_art.inc"

static ycs_type_c_scan_t saved_type_c;
static ycs_lightning_scan_t saved_lightning;
static uint8_t type_c_valid;
static uint8_t lightning_valid;

static void copy_type_c(ycs_type_c_scan_t *target,
                        const ycs_type_c_scan_t *source)
{
    volatile float *destination = target->millivolts;
    for (uint8_t i = 0U; i < 19U; ++i) {
        destination[i] = source->millivolts[i];
    }
}

void ycs_connectors_store_type_c(const ycs_type_c_scan_t *scan)
{
    if (scan != 0) {
        copy_type_c(&saved_type_c, scan);
        type_c_valid = 1U;
    }
}

void ycs_connectors_store_lightning(const ycs_lightning_scan_t *scan)
{
    if (scan != 0) {
        for (uint8_t i = 0U; i < 7U; ++i) {
            saved_lightning.millivolts[i] = scan->millivolts[i];
        }
        lightning_valid = 1U;
    }
}

static const char *const type_c_labels[24] = {
    " GND", "RX1+", "RX1-", "VBUS", "SBU2", " D- ", " D+ ", " CC2",
    "VBUS", "TX2-", "TX2+", " GND", "GND ", "TX1+", "TX1-", "VBUS",
    "CC1 ", " D+ ", " D- ", "SBU1", "VBUS", "RX2-", "RX2+", "GND ",
};

static const char *const lightning_labels[8] = {
    "GND", "L0P", "L0N", "ID0", "PWR", "L1P", "L1N", "ID1",
};

typedef enum {
    OL_GREEN,
    OL_RED,
    LOW_GND,
    TYPE_C_SIGNAL,
} result_rule_t;

static void voltage_text(float volts, char text[6])
{
    /* The original passes the float32 volts to snprintf("%.3f"). Its
     * decimal rounding uses the exact promoted float32 value and ties to
     * even; rounding the millivolt input with +0.5 differs at half steps. */
    double scaled = (double)volts * 1000.0;
    if (scaled < 0.0) {
        scaled = 0.0;
    }
    uint32_t rounded = (uint32_t)scaled;
    double fraction = scaled - (double)rounded;
    if (fraction > 0.5 || (fraction == 0.5 && (rounded & 1U) != 0U)) {
        ++rounded;
    }
    if (rounded > 9999U) {
        rounded = 9999U;
    }
    text[0] = (char)('0' + rounded / 1000U);
    text[1] = '.';
    text[2] = (char)('0' + (rounded / 100U) % 10U);
    text[3] = (char)('0' + (rounded / 10U) % 10U);
    text[4] = (char)('0' + rounded % 10U);
    text[5] = '\0';
}

static void draw_result(uint16_t x, uint16_t y, float millivolts,
                        result_rule_t rule)
{
    const uint16_t green = 0x2EE8U;
    const uint16_t red = 0xF800U;
    const char *label = 0;
    char numeric[6];
    uint16_t background;
    float volts = millivolts / 1000.0f;
    if (volts >= YCS_RESULT_OVERLOAD_V) {
        label = " OL  ";
        background = red;
    } else if (volts > YCS_RESULT_OPEN_V) {
        label = " OL  ";
        background = rule == OL_RED ? red : green;
    } else if ((rule == LOW_GND && volts < YCS_RESULT_GROUND_SENSE_V) ||
               (rule == TYPE_C_SIGNAL && (double)volts < YCS_RESULT_GROUND_V)) {
        label = " GND ";
        background = red;
    } else {
        voltage_text(volts, numeric);
        label = numeric;
        if (rule == TYPE_C_SIGNAL) {
            /* Original 0x15258 renders the surviving numeric branch green;
             * its sub-0.1 V branch already selected red GND above. */
            background = green;
        } else {
            background = volts < (float)YCS_RESULT_GROUND_V ? red : green;
        }
    }
    ycs_lcd_draw_text(x, y, label, 16U, 0U, background);
}

static void draw_next(void)
{
    /* The original flash literal is "NTXT", including its apparent typo. */
    ycs_lcd_draw_han(90U, 263U, 0xA1U, 0xFDU, 16U, 0x2EE8U, 0U);
    ycs_lcd_draw_text(104U, 263U, "NTXT", 16U, 0x2EE8U, 0U);
}

void ycs_connectors_draw_test(void)
{
    ycs_lcd_fill_rect(70U, 117U, 101U, 51U, 0x5458U);
    ycs_lcd_draw_text(92U, 134U, "Test...", 16U, 0U, 0x5458U);
}

void ycs_connectors_draw_type_c(void)
{
    ycs_signal_path_set_monitor(0U);
    ycs_lcd_clear(0U);
    ycs_lcd_fill_rect(41U, 40U, 160U, 213U, 0x1107U);
    ycs_lcd_blit_rgb565(90U, 30U, 63U, 233U, type_c_diagram);
    ycs_lcd_draw_text(50U, 5U, "Type-C", 16U, 0x2DABU, 0U);
    ycs_lcd_draw_text(110U, 5U, "24Pin", 16U, 0x2DABU, 0U);
    for (uint8_t i = 0U; i < 24U; ++i) {
        uint16_t x = i < 12U ? 8U : 203U;
        uint16_t y = (uint16_t)(46U + (i % 12U) * 17U);
        ycs_lcd_draw_text(x, y, type_c_labels[i], 16U, 0xFFFFU, 0U);
    }
    draw_next();
    ycs_battery_draw();
    if (type_c_valid != 0U) {
        /* The stock renderer adds a small bias in place. Redraw from a copy
         * so that repeated page visits cannot accumulate the bias. */
        ycs_type_c_scan_t displayed;
        copy_type_c(&displayed, &saved_type_c);
        ycs_connectors_draw_type_c_results(&displayed);
    }
}

void ycs_connectors_draw_lightning(void)
{
    ycs_signal_path_set_monitor(0U);
    ycs_lcd_clear(0U);
    ycs_lcd_blit_rgb565(85U, 30U, 70U, 230U, lightning_diagram);
    ycs_lcd_fill_rect(155U, 60U, 53U, 173U, 0x1107U);
    ycs_lcd_draw_text(40U, 5U, "Lightning", 16U, 0x2DABU, 0U);
    ycs_lcd_draw_text(120U, 5U, "8Pin", 16U, 0x2DABU, 0U);
    for (uint8_t i = 0U; i < 8U; ++i) {
        ycs_lcd_draw_text(50U, (uint16_t)(80U + i * 17U),
                          lightning_labels[i], 16U, 0xFFFFU, 0U);
    }
    draw_next();
    ycs_battery_draw();
    if (lightning_valid != 0U) {
        ycs_connectors_draw_lightning_results(&saved_lightning);
    }
}

void ycs_connectors_draw_type_c_results(ycs_type_c_scan_t *scan)
{
    static const uint8_t right_index[10] = {9U, 8U, 18U, 16U, 4U,
                                             3U, 2U, 18U, 1U, 0U};
    static const uint8_t left_index[10] = {10U, 11U, 18U, 14U, 13U,
                                            12U, 17U, 18U, 6U, 5U};
    static const result_rule_t rules[10] = {
        TYPE_C_SIGNAL, TYPE_C_SIGNAL, LOW_GND,
        TYPE_C_SIGNAL, OL_RED, OL_RED,
        TYPE_C_SIGNAL, LOW_GND, TYPE_C_SIGNAL,
        TYPE_C_SIGNAL,
    };
    if (scan == 0) {
        return;
    }
    /* Original 0x1C314 adds 10 mV to these four measured slots when each
     * exceeds 3 mV, before dispatching any result row. It changes the
     * stored scan values, so a redraw without rescanning repeats the bias. */
    if (scan->millivolts[4] > 3.0f && scan->millivolts[3] > 3.0f &&
        scan->millivolts[13] > 3.0f && scan->millivolts[12] > 3.0f) {
        scan->millivolts[4] += 10.0f;
        scan->millivolts[3] += 10.0f;
        scan->millivolts[12] += 10.0f;
        scan->millivolts[13] += 10.0f;
    }
    ycs_lcd_draw_text(158U, 46U, " GND ", 16U, 0U, 0x2EE8U);
    ycs_lcd_draw_text(44U, 46U, " GND ", 16U, 0U, 0x2EE8U);
    for (uint8_t row = 0U; row < 10U; ++row) {
        uint16_t y = (uint16_t)(63U + row * 17U);
        draw_result(158U, y, scan->millivolts[right_index[row]], rules[row]);
        draw_result(44U, y, scan->millivolts[left_index[row]], rules[row]);
    }
    ycs_lcd_draw_text(158U, 233U, " GND ", 16U, 0U, 0x2EE8U);
    ycs_lcd_draw_text(44U, 233U, " GND ", 16U, 0U, 0x2EE8U);
}

__attribute__((noinline)) void ycs_connectors_draw_lightning_results(
    const ycs_lightning_scan_t *scan)
{
    static const uint8_t index[7] = {5U, 4U, 3U, 2U, 1U, 0U, 6U};
    static const result_rule_t rules[7] = {
        OL_RED, OL_RED, OL_GREEN, LOW_GND,
        OL_RED, OL_RED, OL_GREEN,
    };
    if (scan == 0) {
        return;
    }
    ycs_lcd_draw_text(160U, 80U, " GND ", 16U, 0U, 0x2EE8U);
    for (uint8_t row = 0U; row < 7U; ++row) {
        draw_result(160U, (uint16_t)(97U + row * 17U),
                    scan->millivolts[index[row]], rules[row]);
    }
}
