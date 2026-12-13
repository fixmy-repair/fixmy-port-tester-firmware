/* Settings hierarchy reconstructed from the photographed device menus.
 * Preference writes are gated by YCS_ALLOW_PREF_FLASH_WRITES. */
#include "ycs_menu.h"
#include "ycs_battery.h"
#include "ycs_connectors.h"
#include "ycs_hdmi.h"
#include "ycs_lcd.h"
#include "ycs_monitor.h"
#include "ycs_usb_monitor.h"
#include "ycs_prefs.h"
#include "ycs_settings.h"
#include "ycs_version.h"
#include "ycs_about_art.inc"
#include "ycs_menu_text.inc"

typedef enum {
    PAGE_TYPE_C,
    PAGE_LIGHTNING,
    PAGE_MONITOR,
    PAGE_SETTINGS,
    PAGE_DISPLAY,
    PAGE_SHUTDOWN,
    PAGE_ROTATION,
    PAGE_HOME,
    PAGE_LANGUAGE,
    PAGE_RESET,
    PAGE_ABOUT,
    PAGE_HDMI,
    PAGE_UPDATE_CONFIRM,
    PAGE_USB_MONITOR,
} page_t;

static page_t current_page;
static uint8_t selected;
static uint8_t shutdown_choice = 3U;
static uint8_t rotation_choice = 2U;
static uint8_t home_choice;
static uint8_t language_choice = 1U;
static uint8_t update_requested;
static uint8_t update_failed;
static char display_version[8] = YCS_VERSION_TEXT;

void ycs_menu_set_display_version(const char version[8])
{
    if (version == 0) {
        return;
    }
    for (uint8_t i = 0U; i < 7U; ++i) {
        display_version[i] = version[i];
    }
    display_version[7] = '\0';
}

static const char *const display_items[] = {
    "ShutdownTime", "ScreenRotation", "DefaultHome",
};
static const char *const shutdown_items[] = {"1min", "5min", "10min", "Never"};
static const char *const rotation_items[] = {"0", "180", "Auto"};
static const char *const home_items[] = {
    "TailDetec", "PowerDetec", "CurveDetec", "MaticRecovery",
};
static const char *const language_items[] = {"", "English"};
static const char *const reset_items[] = {"Confirm", "Cancel"};
static const uint8_t *const display_items_zh[] = {
    menu_display_shutdown, menu_display_rotation, menu_display_home,
};
static const uint8_t *const shutdown_items_zh[] = {
    0, 0, 0, menu_shutdown_never,
};
static const uint8_t *const rotation_items_zh[] = {0, 0, 0};
static const uint8_t *const home_items_zh[] = {
    menu_home_tail, menu_home_power, menu_home_curve, menu_home_recovery,
};
static const uint8_t *const language_items_zh[] = {
    menu_language_chinese, 0,
};
static const uint8_t *const reset_items_zh[] = {
    menu_reset_confirm, menu_reset_cancel,
};

/* The About renderer at 0x19DE0 uses its 16 pixel mixed ASCII/GBK font. */
static void draw_about_line(uint16_t y, const uint8_t *text)
{
    uint16_t width = ycs_lcd_gbk_width(text, 16U);
    uint16_t x = (uint16_t)((YCS_LCD_WIDTH - width) / 2U);
    ycs_lcd_draw_gbk(x, y, text, 16U, 0xF800U, 0U);
}

void ycs_menu_draw_splash(void)
{
    /* 0x18D00 uses the same 111x106 image at 0x34010 as the About page. */
    static const uint8_t product_zh[] = {
        0xCEU, 0xB2U, 0xB2U, 0xE5U, 0xBCU, 0xECU, 0xB2U, 0xE2U,
        0xBFU, 0xECU, 0xB3U, 0xE4U, 0xB5U, 0xE7U, 0xC1U, 0xF7U,
        0xB7U, 0xD6U, 0xCEU, 0xF6U, 0xD2U, 0xC7U, 0x00U,
    };
    ycs_lcd_set_rotation(0U);
    ycs_lcd_clear(0U);
    ycs_lcd_blit_rgb565(65U, 30U, 111U, 106U, about_logo);
    draw_about_line(160U, product_zh);
    draw_about_line(190U, (const uint8_t *)"Tail plug detection fast");
    draw_about_line(210U, (const uint8_t *)"charging current analyzer");
    draw_about_line(230U, (const uint8_t *)"V1.0");
}

static void draw_about(void)
{
    static const uint8_t company_zh[] = {
        0xC9U, 0xEEU, 0xDBU, 0xDAU, 0xCAU, 0xD0U, 0xB3U, 0xA4U,
        0xCBU, 0xB3U, 0xBDU, 0xCCU, 0xD3U, 0xFDU, 0xBFU, 0xC6U,
        0xBCU, 0xBCU, 0xD3U, 0xD0U, 0xCFU, 0xDEU, 0xB9U, 0xABU,
        0xCBU, 0xBEU, 0x00U,
    };
    ycs_lcd_clear(0U);
    ycs_lcd_blit_rgb565(65U, 30U, 111U, 106U, about_logo);
    draw_about_line(160U, company_zh);
    draw_about_line(180U, (const uint8_t *)"Shenzhen YCS Education");
    draw_about_line(200U, (const uint8_t *)"Technology Co., Ltd.");
    draw_about_line(240U, (const uint8_t *)display_version);
    ycs_battery_draw();
}

static void selection_arrows(uint16_t y)
{
    ycs_lcd_draw_menu_arrows((uint16_t)(y + 25U));
}

static void saved_dot_octants(int16_t center_x, int16_t center_y,
                              int16_t x, int16_t y)
{
    const int16_t dx[8] = {x, -x, x, -x, y, -y, y, -y};
    const int16_t dy[8] = {y, y, -y, -y, x, x, -x, -x};
    for (uint8_t i = 0U; i < 8U; ++i) {
        ycs_lcd_fill_rect((uint16_t)(center_x + dx[i]),
                          (uint16_t)(center_y + dy[i]),
                          1U, 1U, 0x07E0U);
    }
}

static void saved_dot(uint16_t row_y)
{
    /* Filled radius-five circle from 0x15E40/0x1D3A8. The source row uses
     * center x=(240-35)-7 and center y=row_y+50/2. */
    int16_t radius = 5;
    int16_t decision = -7;
    for (int16_t x = 0; x <= radius; ++x) {
        for (int16_t y = x; y <= radius; ++y) {
            saved_dot_octants(198, (int16_t)(row_y + 25U), x, y);
        }
        if (decision < 0) {
            decision = (int16_t)(x * 4 + decision + 6);
        } else {
            decision = (int16_t)((x - radius) * 4 + decision + 10);
            --radius;
        }
    }
}

static void draw_list(const char *title, const uint8_t *title_zh,
                      const char *const *items,
                      const uint8_t *const *items_zh,
                      uint8_t item_count, uint8_t saved,
                      uint8_t text_y_offset,
                      uint8_t title_end_en, uint8_t title_end_zh)
{
    uint8_t chinese = language_choice == 0U;
    const uint8_t *shown_title = chinese ? title_zh : (const uint8_t *)title;
    uint16_t title_end = chinese ? title_end_zh : title_end_en;
    uint16_t title_width = ycs_lcd_gbk_width(shown_title, 16U);
    uint16_t title_x = (uint16_t)((title_end - title_width) / 2U);
    ycs_lcd_clear(0U);
    ycs_lcd_draw_gbk(title_x, 5U, shown_title, 16U, 0xFFFFU, 0U);
    for (uint8_t i = 0U; i < item_count; ++i) {
        uint16_t y = (uint16_t)(45U + 52U * i);
        uint16_t x = 55U;
        uint8_t use_zh = (chinese || current_page == PAGE_LANGUAGE) &&
                         items_zh[i] != 0;
        const uint8_t *label = use_zh ? items_zh[i] :
                                (const uint8_t *)items[i];
        if (current_page == PAGE_DISPLAY && !use_zh) {
            x = i == 1U ? 38U : 45U;
        } else if (current_page == PAGE_RESET && !use_zh) {
            x = 45U;
        } else if (current_page == PAGE_HOME) {
            x = use_zh ? 45U : (i == 3U ? 40U : 55U);
        }
        ycs_lcd_fill_rect(35U, y, 170U, 50U, 0x1107U);
        uint16_t text_y = (uint16_t)(y + text_y_offset);
        /* 0x1ABAC draws the last shutdown row five pixels above the three
         * numeric rows in either language. */
        if (current_page == PAGE_SHUTDOWN && i == 3U) {
            text_y = (uint16_t)(y + 12U);
        }
        ycs_lcd_draw_gbk(x, text_y, label, 24U,
                         0xFFFFU, 0x1107U);
        if (i == saved) {
            saved_dot(y);
        }
        if (i == selected) {
            ycs_lcd_fill_rect(35U, y, 171U, 1U, 0xFFFFU);
            ycs_lcd_fill_rect(35U, (uint16_t)(y + 50U), 171U, 1U, 0xFFFFU);
            ycs_lcd_fill_rect(35U, y, 1U, 51U, 0xFFFFU);
            ycs_lcd_fill_rect(205U, y, 1U, 51U, 0xFFFFU);
            selection_arrows(y);
        }
    }
    ycs_lcd_fill_rect(70U, 253U, 100U, 20U, 0x1107U);
    ycs_lcd_draw_gbk(chinese ? 104U : 100U, chinese ? 256U : 254U,
                     chinese ? menu_back : (const uint8_t *)"Back",
                     16U, 0xFFFFU, 0x1107U);
    if (selected == item_count) {
        ycs_lcd_fill_rect(70U, 253U, 101U, 1U, 0xFFFFU);
        ycs_lcd_fill_rect(70U, 273U, 101U, 1U, 0xFFFFU);
        ycs_lcd_fill_rect(70U, 253U, 1U, 21U, 0xFFFFU);
        ycs_lcd_fill_rect(170U, 253U, 1U, 21U, 0xFFFFU);
        ycs_lcd_draw_back_arrows(263U);
    }
    ycs_battery_draw();
}

static void draw_page(void)
{
    /* Original 0x156EC forces upright menus. In Auto, only the Lightning
     * page is inverted; manual 180 degrees applies to the three home pages. */
    uint8_t rotation = 0U;
    if (current_page <= PAGE_MONITOR || current_page == PAGE_HDMI ||
        current_page == PAGE_USB_MONITOR) {
        if (rotation_choice == 1U ||
            (rotation_choice == 2U && current_page == PAGE_LIGHTNING)) {
            rotation = 1U;
        }
    }
    ycs_lcd_set_rotation(rotation);
    switch (current_page) {
    case PAGE_TYPE_C:
        ycs_connectors_draw_type_c();
        break;
    case PAGE_LIGHTNING:
        ycs_connectors_draw_lightning();
        break;
    case PAGE_MONITOR:
        ycs_monitor_draw_base(language_choice == 0U);
        ycs_battery_draw();
        break;
    case PAGE_USB_MONITOR:
        ycs_usb_monitor_draw_base();
        ycs_battery_draw();
        break;
    case PAGE_HDMI:
        ycs_hdmi_draw();
        break;
    case PAGE_SETTINGS:
        ycs_settings_draw(selected, language_choice);
        ycs_battery_draw();
        break;
    case PAGE_DISPLAY:
        draw_list("Set-Display", menu_display_title,
                  display_items, display_items_zh, 3U, 0xFFU, 12U, 220U, 240U);
        break;
    case PAGE_SHUTDOWN:
        draw_list("Automatic power", menu_shutdown_title,
                  shutdown_items, shutdown_items_zh, 4U, shutdown_choice,
                  17U, 190U, 220U);
        break;
    case PAGE_ROTATION:
        draw_list("Screen rotation", menu_rotation_title,
                  rotation_items, rotation_items_zh, 3U, rotation_choice,
                  17U, 190U, 240U);
        ycs_lcd_draw_gbk(67U, 62U,
                          language_choice == 0U ? menu_rotation_fixed_degree :
                          menu_rotation_degree,
                          24U, 0xFFFFU, 0x1107U);
        ycs_lcd_draw_gbk(91U, 114U,
                          language_choice == 0U ? menu_rotation_fixed_degree :
                          menu_rotation_degree,
                          24U, 0xFFFFU, 0x1107U);
        break;
    case PAGE_HOME:
        draw_list("Default Home", menu_home_title,
                  home_items, home_items_zh, 4U, home_choice,
                  12U, 190U, 190U);
        break;
    case PAGE_LANGUAGE:
        draw_list("Language set", menu_language_title,
                  language_items, language_items_zh, 2U, language_choice,
                  17U, 220U, 220U);
        break;
    case PAGE_RESET:
        draw_list("Factory Reset", menu_reset_title,
                  reset_items, reset_items_zh, 2U, 0xFFU,
                  12U, 210U, 240U);
        break;
    case PAGE_UPDATE_CONFIRM:
        draw_list("Update Mode", (const uint8_t *)"Update Mode",
                  reset_items, reset_items_zh, 2U, 0xFFU,
                  12U, 210U, 210U);
        if (update_failed != 0U) {
            ycs_lcd_draw_text(43U, 213U, "Boot unavailable", 16U,
                              0xF800U, 0U);
        }
        break;
    case PAGE_ABOUT:
        draw_about();
        break;
    }
}

static uint8_t choice_count(void)
{
    switch (current_page) {
    case PAGE_SETTINGS: return 6U;
    case PAGE_DISPLAY: return 4U;
    case PAGE_SHUTDOWN: return 5U;
    case PAGE_ROTATION: return 4U;
    case PAGE_HOME: return 5U;
    case PAGE_LANGUAGE: return 3U;
    case PAGE_RESET: return 3U;
    case PAGE_UPDATE_CONFIRM: return 3U;
    default: return 1U;
    }
}

static void go_back(void)
{
    if (current_page == PAGE_SETTINGS) {
        current_page = home_choice == 1U ? PAGE_MONITOR : PAGE_TYPE_C;
    } else if (current_page == PAGE_DISPLAY || current_page == PAGE_LANGUAGE ||
               current_page == PAGE_RESET || current_page == PAGE_ABOUT ||
               current_page == PAGE_UPDATE_CONFIRM) {
        current_page = PAGE_SETTINGS;
    } else {
        current_page = PAGE_DISPLAY;
    }
    selected = 0U;
}

void ycs_menu_init(void)
{
    uint8_t value;
    current_page = PAGE_TYPE_C;
    selected = 0U;
    update_requested = 0U;
    update_failed = 0U;
    language_choice = 0U;
    shutdown_choice = 3U;
    home_choice = 0U;
    rotation_choice = 0U;
    if (ycs_prefs_read_byte(5U, &value) && value <= 1U) {
        language_choice = value;
    }
    if (ycs_prefs_read_byte(6U, &value)) {
        if (value == 1U) { shutdown_choice = 0U; }
        else if (value == 5U) { shutdown_choice = 1U; }
        else if (value == 10U) { shutdown_choice = 2U; }
    }
    if (ycs_prefs_read_byte(7U, &value) && value == 3U) {
        home_choice = 1U;
    }
    if (ycs_prefs_read_byte(8U, &value) && value <= 2U) {
        rotation_choice = value;
    }
    /* Original 0x13350 sets Auto when its 'Q' initialization marker is
     * absent, then saves marker 9 and rotation 8. */
    if (!ycs_prefs_read_byte(9U, &value) || value != 'Q') {
        rotation_choice = 2U;
        (void)ycs_prefs_write_byte(9U, (uint8_t)'Q');
        (void)ycs_prefs_write_byte(8U, 2U);
    }
    /* Original startup 0x18CB8 dispatches the saved home state after
     * loading ID 7; state 1 is TailDetec and state 3 is PowerDetec. */
    current_page = home_choice == 1U ? PAGE_MONITOR : PAGE_TYPE_C;
}

void ycs_menu_draw(void)
{
    draw_page();
}

void ycs_menu_select_connector(ycs_connector_kind_t kind)
{
    if (kind == YCS_CONNECTOR_TYPE_C) {
        if (current_page != PAGE_HDMI) {
            current_page = PAGE_TYPE_C;
        }
        selected = 0U;
    } else if (kind == YCS_CONNECTOR_LIGHTNING) {
        current_page = PAGE_LIGHTNING;
        selected = 0U;
    }
}

uint8_t ycs_menu_monitor_active(void)
{
    return current_page == PAGE_MONITOR || current_page == PAGE_USB_MONITOR;
}

uint8_t ycs_menu_usb_monitor_active(void)
{
    return current_page == PAGE_USB_MONITOR;
}

uint8_t ycs_menu_hdmi_active(void)
{
    return current_page == PAGE_HDMI;
}

uint8_t ycs_menu_monitor_exit_blocked(ycs_button_event_t event,
                                      float bus_volts)
{
    /* Original 0x166FC guards both rotary directions above 0.5 V. The added
     * USB Monitor stays on the same electrical path, so only a turn that
     * exits the two monitor pages needs that warning. */
    if (bus_volts <= 0.5f) {
        return 0U;
    }
    /* Supply and USB Monitor use the same analog path, so switching between
     * them is safe while powered. Keep the stock guard when a turn would
     * leave that path for a connector scan or Settings. */
    return (current_page == PAGE_MONITOR && event == YCS_BUTTON_PB0) ||
           (current_page == PAGE_USB_MONITOR && event == YCS_BUTTON_PA1);
}

uint8_t ycs_menu_connector_state(void)
{
    if (current_page == PAGE_TYPE_C || current_page == PAGE_HDMI) {
        return 1U;
    }
    if (current_page == PAGE_LIGHTNING) {
        return 2U;
    }
    return 3U;
}

uint8_t ycs_menu_shutdown_minutes(void)
{
    static const uint8_t values[] = {1U, 5U, 10U, 0U};
    return values[shutdown_choice];
}

uint8_t ycs_menu_home_active(void)
{
    return current_page <= PAGE_MONITOR || current_page == PAGE_HDMI ||
           current_page == PAGE_USB_MONITOR;
}

uint8_t ycs_menu_chinese(void)
{
    return language_choice == 0U;
}

uint8_t ycs_menu_take_update_request(void)
{
    uint8_t requested = update_requested;
    update_requested = 0U;
    return requested;
}

void ycs_menu_update_failed(void)
{
    update_failed = 1U;
    draw_page();
}

void ycs_menu_handle(ycs_button_event_t event)
{
    uint8_t count = choice_count();
    if (event == YCS_BUTTON_NONE || event == YCS_BUTTON_PA0_LONG) {
        return;
    }
    if (current_page == PAGE_TYPE_C || current_page == PAGE_LIGHTNING ||
        current_page == PAGE_MONITOR || current_page == PAGE_HDMI ||
        current_page == PAGE_USB_MONITOR) {
        page_t next = current_page;
        if (event == YCS_BUTTON_PA1) {
            next = current_page == PAGE_TYPE_C ? PAGE_HDMI :
                   current_page == PAGE_HDMI ? PAGE_LIGHTNING :
                   current_page == PAGE_LIGHTNING ? PAGE_MONITOR :
                   current_page == PAGE_MONITOR ? PAGE_USB_MONITOR :
                   PAGE_SETTINGS;
        } else if (event == YCS_BUTTON_PB0) {
            next = current_page == PAGE_TYPE_C ? PAGE_SETTINGS :
                   current_page == PAGE_HDMI ? PAGE_TYPE_C :
                   current_page == PAGE_LIGHTNING ? PAGE_HDMI :
                   current_page == PAGE_MONITOR ? PAGE_LIGHTNING :
                   PAGE_MONITOR;
        }
        if (next != current_page) {
            current_page = next;
            selected = 0U;
            draw_page();
        }
        return;
    }
    /* Original About handler 0x17FB4 returns to Settings for either rotary
     * direction as well as a short press. It has no selectable rows. */
    if (current_page == PAGE_ABOUT) {
        go_back();
        draw_page();
        return;
    }
    /* Original reset rows are contiguous with Language in the event table.
     * Their boundary turns cross into Language rather than wrapping within
     * the reset dialog (handlers 0x185A0 and 0x18628). */
    if (current_page == PAGE_RESET &&
        ((selected == 0U && event == YCS_BUTTON_PB0) ||
         (selected == 2U && event == YCS_BUTTON_PA1))) {
        selected = selected == 0U ? 2U : 0U;
        current_page = PAGE_LANGUAGE;
        draw_page();
        return;
    }
    if (event == YCS_BUTTON_PA1) {
        selected = (uint8_t)((selected + 1U) % count);
    } else if (event == YCS_BUTTON_PB0) {
        selected = selected == 0U ? (uint8_t)(count - 1U) :
                   (uint8_t)(selected - 1U);
    } else if (event == YCS_BUTTON_PA0_SHORT) {
        if (selected == count - 1U) {
            go_back();
        } else if (current_page == PAGE_SETTINGS) {
            static const page_t pages[] = {
                PAGE_DISPLAY, PAGE_LANGUAGE, PAGE_RESET, PAGE_ABOUT,
                PAGE_UPDATE_CONFIRM,
            };
            current_page = pages[selected];
            selected = 0U;
            update_failed = 0U;
        } else if (current_page == PAGE_DISPLAY) {
            static const page_t pages[] = {
                PAGE_SHUTDOWN, PAGE_ROTATION, PAGE_HOME,
            };
            current_page = pages[selected];
            selected = 0U;
        } else if (current_page == PAGE_SHUTDOWN) {
            static const uint8_t minutes[] = {1U, 5U, 10U, 0U};
            shutdown_choice = selected;
            (void)ycs_prefs_write_byte(6U, minutes[selected]);
            go_back();
        } else if (current_page == PAGE_ROTATION) {
            rotation_choice = selected;
            (void)ycs_prefs_write_byte(8U, selected);
            go_back();
        } else if (current_page == PAGE_HOME) {
            /* Original handlers 0x18284/0x18364 save TailDetec and
             * PowerDetec. Pressing CurveDetec or MaticRecovery is a no-op
             * in handlers 0x18324/0x18244. */
            if (selected < 2U) {
                home_choice = selected;
                (void)ycs_prefs_write_byte(7U, selected == 0U ? 1U : 3U);
                go_back();
            }
        } else if (current_page == PAGE_LANGUAGE) {
            language_choice = selected;
            (void)ycs_prefs_write_byte(5U, selected);
            go_back();
        } else if (current_page == PAGE_RESET) {
            if (selected == 0U) {
                /* Handler 0x185A0 restores language=0, home=1,
                 * rotation=2, shutdown=0, in this flash write order. */
                language_choice = 0U;
                home_choice = 0U;
                rotation_choice = 2U;
                shutdown_choice = 3U;
                (void)ycs_prefs_write_byte(6U, 0U);
                (void)ycs_prefs_write_byte(8U, 2U);
                (void)ycs_prefs_write_byte(7U, 1U);
                (void)ycs_prefs_write_byte(5U, 0U);
            }
            go_back();
        } else if (current_page == PAGE_UPDATE_CONFIRM) {
            if (selected == 0U) {
                update_requested = 1U;
            } else {
                go_back();
            }
        } else {
            go_back();
        }
    }
    draw_page();
}
