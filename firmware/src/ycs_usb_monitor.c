/* Read-only USB-C electrical monitor using the existing Supply Monitor path.
 * A 5 V to higher-VBUS transition is an observation, not a PD packet decode. */
#include "ycs_usb_monitor.h"
#include "ycs_lcd.h"
#include "ycs_signal_select.h"

typedef struct {
    float bus;
    float current;
    float power;
    uint16_t d_plus;
    uint16_t d_minus;
    uint16_t cc1;
    uint16_t cc2;
    uint8_t valid;
    uint8_t held;
    uint8_t saw_five;
    uint8_t saw_step;
} usb_observation_t;

static usb_observation_t latest;

static void format_thousandths(float value, char out[8])
{
    uint32_t milli = value > 0.0f ? (uint32_t)(value * 1000.0f + 0.5f) : 0U;
    if (milli > 99999U) {
        milli = 99999U;
    }
    uint32_t whole = milli / 1000U;
    out[0] = whole >= 10U ? (char)('0' + whole / 10U) : ' ';
    out[1] = (char)('0' + whole % 10U);
    out[2] = '.';
    out[3] = (char)('0' + (milli / 100U) % 10U);
    out[4] = (char)('0' + (milli / 10U) % 10U);
    out[5] = (char)('0' + milli % 10U);
    out[6] = '\0';
}

static void format_adc(uint16_t raw, char out[6])
{
    uint32_t centivolts = ((uint32_t)raw * 330U + 2048U) / 4096U;
    out[0] = (char)('0' + centivolts / 100U);
    out[1] = '.';
    out[2] = (char)('0' + (centivolts / 10U) % 10U);
    out[3] = (char)('0' + centivolts % 10U);
    out[4] = 'V';
    out[5] = '\0';
}

void ycs_usb_monitor_store_sample(float bus_volts, float current_amps,
                                  float power_watts, uint16_t d_plus,
                                  uint16_t d_minus, uint16_t cc1,
                                  uint16_t cc2)
{
    if (bus_volts < 0.5f && latest.valid != 0U && latest.bus >= 0.5f) {
        latest.held = 1U;
        return;
    }
    if (bus_volts < 0.5f && latest.held != 0U) {
        return;
    }
    if (latest.held != 0U && bus_volts >= 0.5f) {
        latest.saw_five = 0U;
        latest.saw_step = 0U;
    }
    latest.bus = bus_volts;
    latest.current = current_amps;
    latest.power = power_watts;
    latest.d_plus = d_plus;
    latest.d_minus = d_minus;
    latest.cc1 = cc1;
    latest.cc2 = cc2;
    latest.valid = 1U;
    latest.held = 0U;
    if (bus_volts >= 4.5f && bus_volts <= 5.5f) {
        latest.saw_five = 1U;
    } else if (bus_volts > 5.5f && latest.saw_five != 0U) {
        latest.saw_step = 1U;
    }
}

void ycs_usb_monitor_draw_base(void)
{
    ycs_signal_path_set_monitor(1U);
    ycs_lcd_clear(0U);
    ycs_lcd_draw_text(64U, 5U, "USB Monitor", 16U, 0xFFFFU, 0U);
    ycs_lcd_fill_rect(5U, 35U, 230U, 43U, 0x0C9EU);
    ycs_lcd_fill_rect(5U, 81U, 230U, 43U, 0x2EE8U);
    ycs_lcd_fill_rect(5U, 127U, 230U, 43U, 0x73AFU);
    ycs_lcd_draw_text(11U, 45U, "VBUS", 16U, 0xFFFFU, 0x0C9EU);
    ycs_lcd_draw_text(11U, 91U, "IBUS", 16U, 0U, 0x2EE8U);
    ycs_lcd_draw_text(11U, 137U, "PWR", 16U, 0xFFFFU, 0x73AFU);
    ycs_lcd_draw_text(211U, 44U, "V", 24U, 0xFFFFU, 0x0C9EU);
    ycs_lcd_draw_text(211U, 90U, "A", 24U, 0U, 0x2EE8U);
    ycs_lcd_draw_text(211U, 136U, "W", 24U, 0xFFFFU, 0x73AFU);
    ycs_lcd_draw_text(8U, 179U, "CC1", 16U, 0x01CFU, 0U);
    ycs_lcd_draw_text(124U, 179U, "CC2", 16U, 0x2B12U, 0U);
    ycs_lcd_draw_text(8U, 201U, "D+", 16U, 0x841FU, 0U);
    ycs_lcd_draw_text(124U, 201U, "D-", 16U, 0xF81FU, 0U);
    ycs_lcd_draw_text(8U, 260U, "DC only / no packet decode", 12U,
                      0x7BEFU, 0U);
    ycs_usb_monitor_draw_sample();
}

void ycs_usb_monitor_draw_sample(void)
{
    char value[8];
    char aux[6];
    const char *status;
    if (latest.valid == 0U) {
        return;
    }
    format_thousandths(latest.bus, value);
    ycs_lcd_fill_rect(91U, 42U, 114U, 30U, 0x0C9EU);
    ycs_lcd_draw_text(91U, 42U, value, 24U, 0xFFFFU, 0x0C9EU);
    format_thousandths(latest.current, value);
    ycs_lcd_fill_rect(91U, 88U, 114U, 30U, 0x2EE8U);
    ycs_lcd_draw_text(91U, 88U, value, 24U, 0U, 0x2EE8U);
    format_thousandths(latest.power, value);
    ycs_lcd_fill_rect(91U, 134U, 114U, 30U, 0x73AFU);
    ycs_lcd_draw_text(91U, 134U, value, 24U, 0xFFFFU, 0x73AFU);
    format_adc(latest.cc1, aux);
    ycs_lcd_fill_rect(39U, 179U, 60U, 16U, 0U);
    ycs_lcd_draw_text(39U, 179U, aux, 16U, 0xFFFFU, 0U);
    format_adc(latest.cc2, aux);
    ycs_lcd_fill_rect(155U, 179U, 60U, 16U, 0U);
    ycs_lcd_draw_text(155U, 179U, aux, 16U, 0xFFFFU, 0U);
    format_adc(latest.d_plus, aux);
    ycs_lcd_fill_rect(39U, 201U, 60U, 16U, 0U);
    ycs_lcd_draw_text(39U, 201U, aux, 16U, 0xFFFFU, 0U);
    format_adc(latest.d_minus, aux);
    ycs_lcd_fill_rect(155U, 201U, 60U, 16U, 0U);
    ycs_lcd_draw_text(155U, 201U, aux, 16U, 0xFFFFU, 0U);
    status = latest.held != 0U ? "HOLD: disconnected" :
             latest.saw_step != 0U ? "VBUS step above 5V" :
             latest.bus > 5.5f ? "VBUS above 5V" :
             latest.bus >= 4.5f ? "VBUS near 5V" : "VBUS off / other";
    ycs_lcd_fill_rect(8U, 228U, 224U, 18U, 0U);
    ycs_lcd_draw_text(8U, 228U, status, 16U,
                      latest.saw_step != 0U ? 0x2EE8U : 0xFFFFU, 0U);
}
