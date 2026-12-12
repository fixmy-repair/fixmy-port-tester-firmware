/* HDMI pin view for the Mozzwald HDMI-T824-01 diagnostic breakout.
 * The manufacturer's silkscreen maps HDMI 1..10 to Type-C B11..B02 and
 * HDMI 11..19 to Type-C A02..A10. The YCS scan routing is reconstructed;
 * its individual pin routing still needs physical validation. */
#include "ycs_hdmi.h"
#include "ycs_battery.h"
#include "ycs_lcd.h"
#include "ycs_signal_select.h"
#include "ycs_result_thresholds.h"
#include "ycs_hdmi_diagram.inc"

static const uint8_t scan_slot[19] = {
    10U, 11U, 18U, 14U, 13U, 12U, 17U, 18U, 6U, 5U,
    9U, 8U, 18U, 16U, 4U, 3U, 2U, 18U, 1U,
};
static const char *const signal_name[19] = {
    "D2+", "D2S", "D2-", "D1+", "D1S", "D1-", "D0+", "D0S", "D0-",
    "CK+", "CKS", "CK-", "CEC", "UTIL", "SCL", "SDA", "GND", "+5V", "HPD",
};
static ycs_type_c_scan_t latest_scan;
static uint8_t scan_valid;

/* Share the stock Type-C signal cutoffs. HDMI uses yellow for the original
 * green OL branch because its per-pin expected ranges are not established. */
static uint8_t is_ground(float millivolts)
{
    float volts = millivolts / 1000.0f;
    return (double)volts < YCS_RESULT_GROUND_V;
}

static __attribute__((noinline)) uint16_t reading_color(uint8_t pin,
                                                         float millivolts)
{
    if (!scan_valid) {
        return 0x1107U;
    }
    float volts = millivolts / 1000.0f;
    if (volts >= YCS_RESULT_OVERLOAD_V) {
        return 0xF800U;
    }
    if (pin == 17U) {
        return is_ground(millivolts) ? 0x2EE8U : 0xFFE0U;
    }
    if (is_ground(millivolts)) {
        return 0xF800U;
    }
    return volts > YCS_RESULT_OPEN_V ? 0xFFE0U : 0x2EE8U;
}

/* Keep the contact map callable for independent binary-level verification. */
__attribute__((noinline)) uint8_t ycs_hdmi_scan_slot(uint8_t hdmi_pin)
{
    return hdmi_pin >= 1U && hdmi_pin <= 19U ? scan_slot[hdmi_pin - 1U] : 0xFFU;
}

void ycs_hdmi_set_scan(const ycs_type_c_scan_t *scan)
{
    if (scan == 0) {
        return;
    }
    for (uint8_t i = 0U; i < 19U; ++i) {
        latest_scan.millivolts[i] = scan->millivolts[i];
    }
    scan_valid = 1U;
}

void ycs_hdmi_clear_scan(void)
{
    scan_valid = 0U;
}

static void reading_text(float millivolts, char out[5])
{
    if (!scan_valid) {
        out[0] = '-'; out[1] = '-'; out[2] = '.';
        out[3] = '-'; out[4] = '-';
        return;
    }
    if (millivolts / 1000.0f > YCS_RESULT_OPEN_V) {
        out[0] = ' '; out[1] = 'O'; out[2] = 'L';
        out[3] = ' '; out[4] = ' ';
        return;
    }
    if (!(millivolts >= 0.0f)) {
        millivolts = 0.0f;
    }
    uint16_t mv = (uint16_t)(millivolts + 0.5f);
    out[0] = (char)('0' + mv / 1000U);
    out[1] = '.';
    out[2] = (char)('0' + (mv / 100U) % 10U);
    out[3] = (char)('0' + (mv / 10U) % 10U);
    out[4] = (char)('0' + mv % 10U);
}

void ycs_hdmi_draw(void)
{
    ycs_signal_path_set_monitor(0U);
    ycs_lcd_clear(0U);
    ycs_lcd_fill_rect(42U, 40U, 42U, 213U, 0x1107U);
    ycs_lcd_fill_rect(156U, 40U, 42U, 213U, 0x1107U);
    ycs_lcd_blit_rgb565(84U, 30U, 72U, 233U, hdmi_diagram);
    ycs_lcd_draw_text(50U, 5U, "HDMI 19Pin", 16U, 0x2DABU, 0U);
    for (uint8_t row = 0U; row < 10U; ++row) {
        for (uint8_t side = 0U; side < 2U; ++side) {
            uint8_t pin = (uint8_t)(row * 2U + side + 1U);
            if (pin > 19U) {
                continue;
            }
            uint16_t y = (uint16_t)(49U + row * 20U);
            char reading[5];
            char display[6];
            char pin_number[3];
            const char *name = signal_name[pin - 1U];
            float millivolts = latest_scan.millivolts[ycs_hdmi_scan_slot(pin)];
            uint16_t color = reading_color(pin, millivolts);
            uint16_t foreground = scan_valid ? 0U : 0xFFFFU;
            uint8_t n = 0U;
            reading_text(millivolts, reading);
            uint8_t open = reading[1] == 'O' && reading[2] == 'L';
            if (scan_valid && is_ground(millivolts)) {
                display[0] = ' ';
                display[1] = 'G';
                display[2] = 'N';
                display[3] = 'D';
                display[4] = ' ';
                n = 5U;
            } else if (open) {
                display[n++] = 'O';
                display[n++] = 'L';
            } else {
                for (uint8_t j = 0U; j < 5U; ++j) {
                    display[n++] = reading[j];
                }
            }
            display[n] = '\0';
            pin_number[0] = (char)('0' + pin / 10U);
            pin_number[1] = (char)('0' + pin % 10U);
            pin_number[2] = '\0';
            if (side == 0U) {
                ycs_lcd_draw_text(8U, y - 2U, name, 16U, 0xFFFFU, 0U);
                if (scan_valid) {
                    ycs_lcd_fill_rect(42U, y, 42U, 16U, color);
                }
                ycs_lcd_draw_text(44U, y, display, 12U, foreground, color);
                ycs_lcd_draw_text(94U, y, pin_number, 12U, 0U, 0xFFFFU);
            } else {
                uint8_t name_length = 0U;
                while (name[name_length] != '\0') {
                    ++name_length;
                }
                if (scan_valid) {
                    ycs_lcd_fill_rect(156U, y, 42U, 16U, color);
                }
                ycs_lcd_draw_text(158U, y, display, 12U, foreground, color);
                ycs_lcd_draw_text((uint16_t)(232U - name_length * 8U),
                                  y - 2U, name, 16U, 0xFFFFU, 0U);
                ycs_lcd_draw_text(136U, y, pin_number, 12U, 0U, 0xFFFFU);
            }
        }
    }
    ycs_lcd_draw_han(90U, 263U, 0xA1U, 0xFDU, 16U, 0x2EE8U, 0U);
    ycs_lcd_draw_text(104U, 263U, "NEXT", 16U, 0x2EE8U, 0U);
    ycs_battery_draw();
}
