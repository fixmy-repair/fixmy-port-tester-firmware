/* The original draws the static Supply Monitor layout in
 * draw_supply_monitor (0x1905C). Dynamic data collection is separate. */
#include "ycs_monitor.h"
#include "ycs_adc.h"
#include "ycs_lcd.h"
#include "ycs_power.h"
#include "ycs_signal_select.h"
#include "ycs_monitor_icons.inc"

static void outline(uint16_t x, uint16_t y, uint16_t width, uint16_t height)
{
    ycs_lcd_fill_rect(x, y, width, 1U, 0xFFFFU);
    ycs_lcd_fill_rect(x, (uint16_t)(y + height - 1U), width, 1U, 0xFFFFU);
    ycs_lcd_fill_rect(x, y, 1U, height, 0xFFFFU);
    ycs_lcd_fill_rect((uint16_t)(x + width - 1U), y, 1U, height, 0xFFFFU);
}

static void format_primary(float value, char text[6])
{
    double scaled = (double)value * 1000.0;
    if (scaled < 0.0) {
        scaled = 0.0;
    }
    uint32_t milli = (uint32_t)scaled;
    double fraction_part = scaled - (double)milli;
    if (fraction_part > 0.5 ||
        (fraction_part == 0.5 && (milli & 1U) != 0U)) {
        ++milli;
    }
    uint32_t whole = milli / 1000U;
    uint32_t fraction = milli % 1000U;
    uint8_t index = 0U;
    char reversed[10];
    uint8_t count = 0U;
    do {
        reversed[count++] = (char)('0' + whole % 10U);
        whole /= 10U;
    } while (whole != 0U && count < sizeof(reversed));
    while (count != 0U && index < 5U) {
        text[index++] = reversed[--count];
    }
    if (index < 5U) {
        text[index++] = '.';
    }
    if (index < 5U) text[index++] = (char)('0' + fraction / 100U);
    if (index < 5U) text[index++] = (char)('0' + (fraction / 10U) % 10U);
    if (index < 5U) text[index++] = (char)('0' + fraction % 10U);
    text[index] = '\0';
}

void ycs_monitor_limit_sample(float bus_volts, volatile float *current_amps,
                              volatile float *power_watts)
{
    if (current_amps == 0 || power_watts == 0) {
        return;
    }
    if (bus_volts == 0.0f) {
        *current_amps = 0.0f;
        *power_watts = 0.0f;
    } else if ((double)*current_amps > 6.8 && bus_volts <= 3.0f) {
        *current_amps = 0.0f;
    }
}

void ycs_monitor_draw_base(uint8_t chinese)
{
    static const uint8_t chinese_title[] = {
        'P', 'o', 'w', 'e', 'r', 0xB9U, 0xA9U, 0xB5U,
        0xE7U, 0xBCU, 0xE0U, 0xBFU, 0xD8U, 0U,
    };
    ycs_signal_path_set_monitor(1U);
    ycs_lcd_clear(0U);
    /* Centered by the original FUN_16A4C over x=0..200. */
    if (chinese != 0U) {
        ycs_lcd_draw_gbk(48U, 5U, chinese_title, 16U, 0xFFFFU, 0U);
    } else {
        ycs_lcd_draw_text(44U, 5U, "Supply Monitor", 16U, 0xFFFFU, 0U);
    }
    ycs_lcd_draw_text(68U, 260U, "-----N/A-----", 16U, 0xFFFFU, 0U);
    /* Row x/y/height/gap come from literal 0x1945C: 05 23 32 02. */
    ycs_lcd_fill_rect(5U, 35U, 230U, 50U, 0x0C9EU);
    ycs_lcd_fill_rect(5U, 87U, 230U, 50U, 0x2EE8U);
    ycs_lcd_fill_rect(5U, 139U, 230U, 50U, 0x73AFU);
    ycs_lcd_draw_text(185U, 35U, "VBUS", 24U, 0xFFFFU, 0x0C9EU);
    ycs_lcd_draw_text(205U, 61U, "V", 24U, 0xFFFFU, 0x0C9EU);
    ycs_lcd_draw_text(185U, 88U, "IBUS", 24U, 0xFFFFU, 0x2EE8U);
    ycs_lcd_draw_text(205U, 112U, "A", 24U, 0xFFFFU, 0x2EE8U);
    ycs_lcd_draw_text(190U, 140U, "PWR", 24U, 0xFFFFU, 0x73AFU);
    ycs_lcd_draw_text(200U, 165U, "W", 24U, 0xFFFFU, 0x73AFU);

    /* 0x1905C draws inclusive outlines ending at y=216 and y=238. */
    outline(5U, 191U, 71U, 26U);
    outline(76U, 191U, 81U, 26U);
    outline(157U, 191U, 79U, 26U);
    outline(5U, 213U, 71U, 26U);
    outline(76U, 213U, 81U, 26U);
    outline(157U, 213U, 79U, 26U);
    outline(15U, 193U, 26U, 16U);
    ycs_lcd_fill_rect(15U, 210U, 26U, 1U, 0xFFFFU);
    ycs_lcd_draw_han(51U, 194U, 0xA1U, 0xC1U, 16U, 0xFFFFU, 0U);
    ycs_lcd_draw_text(80U, 194U, "D +", 16U, 0x841FU, 0U);
    ycs_lcd_draw_text(162U, 194U, "D -", 16U, 0xF81FU, 0U);
    ycs_lcd_draw_text(80U, 218U, "CC1", 16U, 0x01CFU, 0U);
    ycs_lcd_draw_text(162U, 218U, "CC2", 16U, 0x2B12U, 0U);
    ycs_lcd_blit_rgb565(13U, 222U, 12U, 14U, monitor_thermometer_icon);
    ycs_lcd_draw_han(51U, 220U, 0xA1U, 0xE6U, 16U, 0xFFFFU, 0U);
    /* Original 0x1905C formats three zero readings on every entry to this
     * page. Live values are drawn later by the 51-tick monitor refresh. */
    ycs_lcd_draw_text(40U, 88U, "0.000", 48U, 0xFFFFU, 0x2EE8U);
    ycs_lcd_draw_text(40U, 37U, "0.000", 48U, 0xFFFFU, 0x0C9EU);
    ycs_lcd_draw_text(40U, 140U, "0.000", 48U, 0xFFFFU, 0x73AFU);
}

static void draw_short_warning(uint16_t fill_y, uint16_t color)
{
    ycs_power_beep();
    ycs_lcd_fill_rect(5U, fill_y, 175U, 50U, color);
    ycs_lcd_draw_text(70U, 88U, "SHORT", 24U, 0xF800U, 0x2EE8U);
    ycs_lcd_draw_text(60U, 110U, "CIRCUIT", 24U, 0xF800U, 0x2EE8U);
}

void ycs_monitor_draw_primary(float bus_volts, float current_amps,
                              float power_watts)
{
    char value[6];
    if (bus_volts > 36.0f) {
        draw_short_warning(35U, 0x0C9EU);
    } else {
        format_primary(bus_volts, value);
        ycs_lcd_fill_rect(40U, 37U, 144U, 48U, 0x0C9EU);
        ycs_lcd_draw_text(40U, 37U, value, 48U, 0xFFFFU, 0x0C9EU);
    }
    if ((double)current_amps > 6.8 && bus_volts > 3.0f) {
        draw_short_warning(87U, 0x2EE8U);
    } else {
        format_primary(bus_volts == 0.0f || (double)current_amps > 6.8 ?
                       0.0f : current_amps, value);
        ycs_lcd_fill_rect(40U, 88U, 144U, 48U, 0x2EE8U);
        ycs_lcd_draw_text(40U, 88U, value, 48U, 0xFFFFU, 0x2EE8U);
    }
    format_primary(bus_volts == 0.0f ? 0.0f : power_watts, value);
    ycs_lcd_fill_rect(40U, 140U, 144U, 48U, 0x73AFU);
    ycs_lcd_draw_text(40U, 140U, value, 48U, 0xFFFFU, 0x73AFU);
}

static void draw_aux(uint16_t x, uint16_t y, uint16_t raw)
{
    char value[6];
    /* 0x16E64 rounds only after each single-precision scale and divide.
     * The final %.2f promotion to double uses ties-to-even. */
    volatile float stage = (float)raw * 3.3f;
    stage = stage / 4096.0f;
    stage = stage * 1000.0f;
    stage = stage / 1000.0f;
    double scaled = (double)stage * 100.0;
    uint16_t centivolts = (uint16_t)scaled;
    double fraction = scaled - (double)centivolts;
    if (fraction > 0.5 ||
        (fraction == 0.5 && (centivolts & 1U) != 0U)) {
        ++centivolts;
    }
    if (centivolts > 999U) {
        centivolts = 999U;
    }
    value[0] = (char)('0' + centivolts / 100U);
    value[1] = '.';
    value[2] = (char)('0' + (centivolts / 10U) % 10U);
    value[3] = (char)('0' + centivolts % 10U);
    value[4] = 'V';
    value[5] = '\0';
    ycs_lcd_fill_rect(x, y, 40U, 16U, 0U);
    ycs_lcd_draw_text(x, y, value, 16U, 0xFFFFU, 0U);
}

void ycs_monitor_draw_aux_raw(uint16_t d_plus, uint16_t d_minus,
                              uint16_t cc1, uint16_t cc2)
{
    draw_aux(108U, 218U, cc1);
    draw_aux(190U, 194U, d_minus);
    draw_aux(108U, 194U, d_plus);
    draw_aux(190U, 218U, cc2);
}

void ycs_monitor_draw_temperature(int16_t celsius)
{
    char value[5];
    uint8_t pos = 0U;
    if (celsius < 0) {
        value[pos++] = '-';
        celsius = (int16_t)-celsius;
    }
    if (celsius > 99) {
        celsius = 99;
    }
    if (celsius >= 10) {
        value[pos++] = (char)('0' + celsius / 10);
    }
    value[pos++] = (char)('0' + celsius % 10);
    value[pos] = '\0';
    ycs_lcd_fill_rect(34U, 219U, 17U, 16U, 0U);
    ycs_lcd_draw_text(34U, 219U, value, 16U, 0xFFFFU, 0U);
}

void ycs_monitor_draw_remove_cable(uint8_t chinese)
{
    /* Warning renderer 0x17130: 240x284 display, red box x35..205 and
     * y117..167. The GBK text is copied from flash 0x17284. */
    static const uint8_t message_zh[] = {
        0xC7U, 0xEBU, 0xD2U, 0xC6U, 0xB3U, 0xFDU,
        0xBFU, 0xECU, 0xB3U, 0xE4U, 0xCFU, 0xDFU, 0U,
    };
    const uint16_t red = 0xF800U;
    ycs_lcd_set_rotation(0U);
    ycs_lcd_fill_rect(35U, 117U, 171U, 51U, red);
    if (chinese != 0U) {
        uint16_t width = ycs_lcd_gbk_width(message_zh, 16U);
        ycs_lcd_draw_gbk((uint16_t)((240U - width) / 2U), 134U,
                         message_zh, 16U, 0U, red);
    } else {
        static const uint8_t first[] = "Please remove the";
        static const uint8_t second[] = "fast charging cable";
        uint16_t first_width = ycs_lcd_gbk_width(first, 16U);
        uint16_t second_width = ycs_lcd_gbk_width(second, 16U);
        ycs_lcd_draw_gbk((uint16_t)((240U - first_width) / 2U), 127U,
                         first, 16U, 0U, red);
        ycs_lcd_draw_gbk((uint16_t)((240U - second_width) / 2U), 143U,
                         second, 16U, 0U, red);
    }
}
