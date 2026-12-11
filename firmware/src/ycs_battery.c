/* Battery indicator, warning, and thresholds recovered from 0x18958 and
 * warning renderer 0x106C0. */
#include "ycs_battery.h"
#include "ycs_adc.h"
#include "ycs_lcd.h"

#include "hc32_ll_gpio.h"

static uint8_t low_warning_shown;
/* GBK text at original flash address 0x107C8: 电量不足. */
static const uint8_t battery_low_zh[] = {0xB5U, 0xE7U, 0xC1U, 0xBFU,
                                         0xB2U, 0xBBU, 0xD7U, 0xE3U, 0U};

static void draw_battery_sample(uint16_t adc, uint8_t charging)
{
    static uint8_t charging_frame = 1U;
    uint8_t bars;
    const uint16_t green = 0x2EE8U;

    ycs_lcd_fill_rect(160U, 5U, 35U, 1U, green);
    /* Original 0x15DF6 line drawing omits the lower-right endpoint. */
    ycs_lcd_fill_rect(160U, 19U, 34U, 1U, green);
    ycs_lcd_fill_rect(160U, 5U, 1U, 15U, green);
    ycs_lcd_fill_rect(194U, 5U, 1U, 14U, green);
    ycs_lcd_fill_rect(194U, 9U, 3U, 7U, green);

    if (charging) {
        if (adc > 0xA39U) {
            bars = 4U;
        } else {
            /* 0x18958 draws only newly lit bars for frames 1-4. Its fifth
             * frame clears the entire inner field in one rectangle. */
            if (charging_frame == 0U) {
                ycs_lcd_fill_rect(162U, 7U, 31U, 11U, 0U);
                charging_frame = 1U;
                return;
            }
            bars = charging_frame;
            charging_frame = charging_frame == 4U ? 0U :
                             (uint8_t)(charging_frame + 1U);
            for (uint8_t i = 0U; i < bars; ++i) {
                ycs_lcd_fill_rect((uint16_t)(162U + i * 8U), 7U,
                                  7U, 11U, green);
            }
            return;
        }
    } else if (adc >= 0xA25U) {
        bars = 4U;
    } else if (adc >= 0x9C5U) {
        bars = 3U;
    } else if (adc >= 0x964U) {
        bars = 2U;
    } else if (adc >= 0x8F5U) {
        bars = 1U;
    } else {
        bars = 0U;
    }
    for (uint8_t i = 0U; i < 4U; ++i) {
        ycs_lcd_fill_rect((uint16_t)(162U + i * 8U), 7U, 7U, 11U,
                          i < bars ? green : 0U);
    }
}

void ycs_battery_draw(void)
{
    uint16_t adc = ycs_adc_read(5U);
    uint8_t charging = GPIO_ReadInputPins(GPIO_PORT_A, GPIO_PIN_09) == PIN_SET;
    draw_battery_sample(adc, charging);
}

static uint8_t battery_sample_events(uint16_t adc, uint8_t charging,
                                     uint8_t home_active)
{
    uint8_t events = 0U;
    if (charging != 0U || adc >= 0x8F5U) {
        low_warning_shown = 0U;
        return 0U;
    }
    if (home_active != 0U && low_warning_shown == 0U) {
        low_warning_shown = 1U;
        events |= YCS_BATTERY_WARN;
    }
    if (adc <= 0x8CAU) {
        events |= YCS_BATTERY_CRITICAL;
    }
    return events;
}

uint8_t ycs_battery_refresh(uint8_t home_active, uint8_t draw)
{
    uint16_t adc = 0U;
    uint8_t valid = ycs_adc_try_read(5U, &adc);
    uint8_t charging = GPIO_ReadInputPins(GPIO_PORT_A, GPIO_PIN_09) == PIN_SET;
    if (draw != 0U) {
        draw_battery_sample(adc, charging);
    }
    if (valid == 0U) {
        return 0U;
    }
    return battery_sample_events(adc, charging, home_active);
}

void ycs_battery_draw_warning(uint8_t chinese)
{
    const uint8_t *label = chinese != 0U ? battery_low_zh :
                           (const uint8_t *)"Battery Is Low";
    uint16_t width = ycs_lcd_gbk_width(label, 16U);
    ycs_lcd_fill_rect(45U, 117U, 151U, 51U, 0xF800U);
    ycs_lcd_draw_gbk((uint16_t)(120U - width / 2U), 134U,
                     label, 16U, 0x0000U, 0xF800U);
}
