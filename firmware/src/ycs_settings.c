/* Settings page reconstructed from 0x197A4 and device photographs. */
#include "ycs_settings.h"
#include "ycs_lcd.h"
#include "ycs_settings_icons.inc"
#include "ycs_menu_text.inc"

typedef struct {
    const char *label;
    const uint8_t *label_zh;
    const uint8_t *icon;
    uint8_t icon_width;
    uint8_t icon_height;
} setting_row_t;

static const setting_row_t rows[] = {
    {"Display", menu_settings_display, settings_display_icon, 17U, 20U},
    {"Language", menu_settings_language, settings_language_icon, 22U, 22U},
    {"Reset", menu_settings_reset, settings_reset_icon, 18U, 18U},
    {"About", menu_settings_about, settings_about_icon, 19U, 19U},
    {"Update Mode", 0, 0, 0U, 0U},
};

void ycs_settings_draw(uint8_t selected_row, uint8_t language_choice)
{
    const uint16_t background = 0x1107U;
    ycs_lcd_clear(0x0000U);
    ycs_lcd_draw_gbk(language_choice == 0U ? 104U : 108U, 5U,
                     language_choice == 0U ? menu_settings_title :
                     (const uint8_t *)"SET",
                     16U, 0xFFFFU, 0x0000U);
    /* Four rows fit above Back. Scroll one row when Update Mode is reached. */
    uint8_t first = selected_row >= 4U ? 1U : 0U;
    for (uint8_t row = 0U; row < 4U; ++row) {
        uint8_t index = (uint8_t)(first + row);
        uint16_t y = (uint16_t)(45U + row * 52U);
        ycs_lcd_fill_rect(35U, y, 170U, 50U, background);
        if (rows[index].icon != 0) {
            ycs_lcd_blit_rgb565(55U, (uint16_t)(y + 15U),
                                 rows[index].icon_width, rows[index].icon_height,
                                 rows[index].icon);
        }
        ycs_lcd_draw_gbk(index == 4U ? 49U : 85U,
                         (uint16_t)(y + 15U),
                         language_choice == 0U && rows[index].label_zh != 0 ?
                         rows[index].label_zh :
                         (const uint8_t *)rows[index].label,
                         24U, 0xFFFFU, background);
        if (selected_row == index) {
            ycs_lcd_fill_rect(35U, y, 171U, 1U, 0xFFFFU);
            ycs_lcd_fill_rect(35U, (uint16_t)(y + 50U), 171U, 1U, 0xFFFFU);
            ycs_lcd_fill_rect(35U, y, 1U, 51U, 0xFFFFU);
            ycs_lcd_fill_rect(205U, y, 1U, 51U, 0xFFFFU);
            ycs_lcd_draw_menu_arrows((uint16_t)(y + 25U));
        }
    }
    ycs_lcd_fill_rect(70U, 253U, 100U, 20U, background);
    ycs_lcd_draw_gbk(language_choice == 0U ? 104U : 100U,
                     language_choice == 0U ? 256U : 254U,
                     language_choice == 0U ? menu_back :
                     (const uint8_t *)"Back",
                     16U, 0xFFFFU, background);
    if (selected_row == 5U) {
        ycs_lcd_fill_rect(70U, 253U, 101U, 1U, 0xFFFFU);
        ycs_lcd_fill_rect(70U, 273U, 101U, 1U, 0xFFFFU);
        ycs_lcd_fill_rect(70U, 253U, 1U, 21U, 0xFFFFU);
        ycs_lcd_fill_rect(170U, 253U, 1U, 21U, 0xFFFFU);
        ycs_lcd_draw_back_arrows(263U);
    }
}
