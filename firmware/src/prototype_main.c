/* Offline integration prototype. Do not install: startup, recovery, and
 * complete application menu behavior are still unverified. */
#include "usb_dev_core.h"
#include "usb_dev_cdc_class.h"
#include "usb_dev_desc.h"
#include "usb_dev_user.h"
#include "ycs_buttons.h"
#include "ycs_battery.h"
#include "ycs_adc.h"
#include "ycs_clock.h"
#include "ycs_command.h"
#include "ycs_connector_scan.h"
#include "ycs_connectors.h"
#include "ycs_hdmi.h"
#include "ycs_frame.h"
#include "ycs_i2c_bus.h"
#include "ycs_lcd.h"
#include "ycs_lcd_bus.h"
#include "ycs_power_monitor.h"
#include "ycs_power.h"
#include "ycs_prefs.h"
#include "ycs_timer.h"
#include "ycs_signal_select.h"
#include "ycs_monitor.h"
#include "ycs_usb_monitor.h"
#include "ycs_menu.h"
#include "ycs_temperature.h"
#include "ycs_stream.h"
#include "ycs_usb_app.h"
#include "ycs_version.h"
#include "hc32_ll_utility.h"
#include "core_cm4.h"

#ifndef YCS_ALLOW_PREF_FLASH_WRITES
#define YCS_ALLOW_PREF_FLASH_WRITES 0
#endif

extern usb_core_instance usb_dev;

volatile float ycs_probe_bus_v;
volatile float ycs_probe_current_a;
volatile float ycs_probe_power_w;

static ycs_stream_t usb_parser;
static ycs_type_c_scan_t type_c_scan;
static ycs_lightning_scan_t lightning_scan;

/* The original command-2 handler stores preference ID 1 = 0x11 and then
 * enters the bootloader at address zero. A full system reset reaches that
 * same boot vector with clean peripheral state. This path remains unverified
 * on the device until its bootloader has been backed up. */
static __attribute__((noinline)) uint8_t enter_usb_update_mode(void)
{
    uint32_t stack;
    uint32_t reset;
    uint32_t vectors = 0U;
    /* Address-zero access must be assembly: C null-pointer dereference is
     * undefined and GCC replaced a prior version with a trap instruction. */
    __asm volatile("ldr %0, [%2]\n ldr %1, [%2, #4]"
                   : "=&r"(stack), "=&r"(reset) : "r"(vectors) : "memory");
    if (stack < 0x1FFF0000U || stack >= 0x20000000U ||
        (reset & 1U) == 0U || (reset & ~1U) >= 0xE000U) {
        return 0U;
    }
    if (ycs_prefs_write_boot_flag() == 0U) {
        return 0U;
    }
    __disable_irq();
    NVIC_SystemReset();
    return 1U;
}

static void pack_u32_be(uint8_t out[4], uint32_t value)
{
    out[0] = (uint8_t)(value >> 24);
    out[1] = (uint8_t)(value >> 16);
    out[2] = (uint8_t)(value >> 8);
    out[3] = (uint8_t)value;
}

/* Keep this callable for an offline byte-for-byte comparison with 0x17AFC. */
static __attribute__((noinline)) void send_monitor_sample(void)
{
    uint8_t payload[8];
    uint8_t encoded[16];
    ycs_frame_t frame = {4U, 5U, 0U, 0U, payload, sizeof(payload)};
    size_t count;
    pack_u32_be(payload, (uint32_t)(ycs_probe_current_a * 10000.0f));
    pack_u32_be(payload + 4, (uint32_t)(ycs_probe_bus_v * 1000.0f));
    count = ycs_frame_encode(encoded, sizeof(encoded), &frame);
    if (count != 0U) {
        (void)ycs_usb_send(encoded, count);
    }
}

typedef struct {
    uint16_t d_plus;
    uint16_t d_minus;
    uint16_t cc1;
    uint16_t cc2;
} monitor_aux_t;

static monitor_aux_t read_monitor_aux(void)
{
    monitor_aux_t aux = {0U, 0U, 0U, 0U};
    /* Original 0x16E64 skips the ADC reads when VBUS is at most 3 V. */
    if (ycs_probe_bus_v > 3.0f) {
        aux.cc1 = ycs_adc_read(10U);
        aux.d_minus = ycs_adc_read(11U);
        aux.d_plus = ycs_adc_read(12U);
        aux.cc2 = ycs_adc_read(13U);
    }
    return aux;
}

static void draw_monitor_aux(uint8_t temperature_valid, int16_t temperature_c,
                             const monitor_aux_t *aux)
{
    if (temperature_valid && temperature_c != 0) {
        ycs_monitor_draw_temperature(temperature_c);
    }
    ycs_monitor_draw_aux_raw(aux->d_plus, aux->d_minus,
                             aux->cc1, aux->cc2);
}

void ycs_app_main(void)
{
    ycs_power_sample_t sample;
    stc_usb_port_identify usb_port = { .u8CoreID = USBFS_CORE_ID };
    uint8_t usb_byte;
    uint8_t info_response[YCS_FRAME_HEADER_SIZE + YCS_INFO_PAYLOAD_SIZE];
    ycs_frame_t request;
    uint8_t telemetry_enabled = 0U;
    ycs_connector_kind_t previous_connector = YCS_CONNECTOR_NONE;
    uint8_t retest_requested = 0U;
    uint8_t temperature_ready = 0U;
    uint8_t temperature_valid = 0U;
    int16_t temperature_c = 0;
    int lcd_ready;
    ycs_clock_init();
    ycs_power_init();
    lcd_ready = ycs_lcd_bus_init() == 0;
    if (lcd_ready) {
        ycs_lcd_init();
    }
    ycs_buttons_init();
    ycs_connector_scan_init();
    ycs_signal_path_init();
    ycs_adc_init_main_inputs();
    ycs_adc_init_channel5();
    ycs_timer_init();
    usb_dev_init(&usb_dev, &usb_port, &user_desc, &class_cdc_cbk, &user_cb);
    if (ycs_temperature_init() == 0) {
        temperature_ready = 1U;
    }
    (void)ycs_i2c_bus_init();
    (void)ycs_power_monitor_init();
    ycs_signal_select_init();
    /* The original app_main_loop explicitly enables IRQs after peripheral
     * setup. A bootloader jump may leave PRIMASK set. */
    __enable_irq();
    ycs_menu_init();
    ycs_timer_set_shutdown_minutes(ycs_menu_shutdown_minutes());
    ycs_timer_start();
    if (lcd_ready) {
        DDL_DelayMS(50U);
        ycs_menu_draw_splash();
        DDL_DelayMS(100U);
        ycs_menu_draw();
    }
    ycs_power_beep();
#if YCS_ALLOW_PREF_FLASH_WRITES
    /* Original 0x133C8 reads ID 0, updates a stale version through 0x1D318,
     * then reads it again between the startup tone and ADC reinitialization.
     * Only the separately built write-enabled trial can enter this path. */
    if (ycs_prefs_version_needs_update() != 0U) {
        (void)ycs_prefs_write_version((const uint8_t *)YCS_VERSION_TEXT);
    }
    {
        char stored_version[8] = {0};
        (void)ycs_prefs_read_version(stored_version);
        ycs_menu_set_display_version(stored_version);
    }
#endif
    /* Original 0x1D744 applies averaging and detection-input setup only
     * after the splash, saved home screen, and startup tone. 0xF9FC
     * reinitializes ADC1; drawing monitor auxiliary values before it could
     * use unconfigured channels 10 and 13. */
    ycs_adc_enable_averaging();
    ycs_adc_init_detection_inputs(ycs_menu_connector_state());
    DDL_DelayMS(50U);
    /* The original home renderer draws zero fields; 0x13404 waits for its
     * 51-tick gate before the first monitor sample and OTS read. */
    for (;;) {
        if (ycs_timer_take_refresh() != 0U) {
            uint8_t battery_events = ycs_battery_refresh(
                ycs_menu_home_active(), (uint8_t)lcd_ready);
            if ((battery_events & YCS_BATTERY_WARN) != 0U) {
                if (lcd_ready) {
                    ycs_battery_draw_warning(ycs_menu_chinese());
                }
                ycs_power_beep();
                DDL_DelayMS(1000U);
                DDL_DelayMS(1000U);
                ycs_power_beep();
                if (lcd_ready) {
                    ycs_menu_draw();
                }
            }
            if ((battery_events & YCS_BATTERY_CRITICAL) != 0U) {
                ycs_power_off();
            }
        }
        ycs_connector_kind_t connector =
            ycs_connector_detect_activity(ycs_menu_connector_state());
        /* A short press on a test page requests a fresh driven scan even
         * when the same connector remains attached. */
        if (retest_requested != 0U && connector == YCS_CONNECTOR_NONE &&
            previous_connector != YCS_CONNECTOR_NONE) {
            connector = previous_connector;
        }
        if (connector != previous_connector ||
            (retest_requested != 0U && connector != YCS_CONNECTOR_NONE)) {
            retest_requested = 0U;
            previous_connector = connector;
            if (connector == YCS_CONNECTOR_TYPE_C) {
                if (lcd_ready) {
                    ycs_connectors_draw_test();
                }
                ycs_connector_scan_type_c(&type_c_scan);
                ycs_connectors_store_type_c(&type_c_scan);
                ycs_hdmi_set_scan(&type_c_scan);
                ycs_menu_select_connector(connector);
                if (lcd_ready) {
                    ycs_menu_draw();
                }
            } else if (connector == YCS_CONNECTOR_LIGHTNING) {
                if (lcd_ready) {
                    ycs_connectors_draw_test();
                }
                ycs_connector_scan_lightning(&lightning_scan);
                ycs_connectors_store_lightning(&lightning_scan);
                ycs_menu_select_connector(connector);
                if (lcd_ready) {
                    ycs_menu_draw();
                }
            } else {
                /* Keep the last result visible after a probe is lifted. */
            }
        }
        if (connector == YCS_CONNECTOR_NONE) {
            retest_requested = 0U;
        }
        if (ycs_menu_monitor_active() && ycs_timer_take_mode() != 0U) {
            ycs_monitor_mode_before_sample();
        }
        if (ycs_menu_monitor_active() && ycs_timer_take_monitor() != 0U) {
            if (ycs_menu_monitor_active() &&
                ycs_power_monitor_sample(&sample) == 0) {
                ycs_probe_bus_v = ycs_power_bus_volts(sample.bus_voltage_raw);
                ycs_probe_current_a = ycs_power_current_amps(sample.current_raw);
                ycs_probe_power_w = ycs_power_watts(sample.power_raw);
                ycs_monitor_mode_after_sample(ycs_probe_bus_v,
                                              ycs_probe_current_a);
                ycs_monitor_limit_sample(ycs_probe_bus_v,
                                         &ycs_probe_current_a,
                                         &ycs_probe_power_w);
            }
            /* Original 0x13404 calls 0x16E64 on each monitor update; that
             * renderer polls OTS through 0x133E4 before drawing temperature. */
            if (temperature_ready) {
                float celsius;
                temperature_valid = ycs_temperature_read(&celsius) == 0;
                if (temperature_valid) {
                    temperature_c = (int16_t)celsius;
                }
            }
            if (lcd_ready && ycs_menu_monitor_active()) {
                monitor_aux_t aux = read_monitor_aux();
                ycs_usb_monitor_store_sample(ycs_probe_bus_v,
                    ycs_probe_current_a, ycs_probe_power_w, aux.d_plus,
                    aux.d_minus, aux.cc1, aux.cc2);
                if (ycs_menu_usb_monitor_active()) {
                    ycs_usb_monitor_draw_sample();
                } else {
                    ycs_monitor_draw_primary(ycs_probe_bus_v,
                                             ycs_probe_current_a,
                                             ycs_probe_power_w);
                    draw_monitor_aux(temperature_valid, temperature_c, &aux);
                }
            }
        }
        ycs_button_event_t event = ycs_buttons_poll();
        /* Original 0x1D744 drains received USB frames after polling the
         * knob and before dispatching the saved button event. */
        while (ycs_usb_take(&usb_byte)) {
            if (ycs_stream_feed(&usb_parser, usb_byte, &request) != 1) {
                continue;
            }
            if (request.model == 1U && request.command == 4U) {
                size_t count = ycs_command_info_from_chip(
                    &request, info_response, sizeof(info_response));
                if (count != 0U) {
                    (void)ycs_usb_send(info_response, count);
                }
            } else if (request.model == 1U && request.command == 1U) {
                size_t count = ycs_command_ping(
                    &request, info_response, sizeof(info_response));
                if (count != 0U) {
                    (void)ycs_usb_send(info_response, count);
                    /* 0x1248C clears the mode counter at +0x14. The
                     * measurement counter at +0x20 keeps running. */
                    ycs_timer_reset_mode();
                }
            } else if (request.model == 4U && request.command == 2U &&
                       request.payload_length == 1U &&
                       request.payload[0] == 0U) {
                if (enter_usb_update_mode() == 0U) {
                    uint8_t rejected = (uint8_t)'N';
                    ycs_frame_t response = {4U, 2U, request.arg0, 1U,
                                            &rejected, 1U};
                    size_t count = ycs_frame_encode(info_response,
                        sizeof(info_response), &response);
                    if (count != 0U) {
                        (void)ycs_usb_send(info_response, count);
                    }
                }
            } else if (request.model == 4U && request.command == 5U &&
                       request.payload_length == 1U) {
                telemetry_enabled = request.payload[0] == 0U;
            }
        }
        if (event != YCS_BUTTON_NONE) {
            ycs_power_beep();
            ycs_timer_note_button();
        }
        if (event == YCS_BUTTON_PA0_LONG) {
            ycs_power_off();
        }
        if (lcd_ready && event != YCS_BUTTON_NONE) {
            if (ycs_menu_monitor_exit_blocked(event, ycs_probe_bus_v)) {
                ycs_monitor_draw_remove_cable(ycs_menu_chinese());
                DDL_DelayMS(1000U);
                DDL_DelayMS(1000U);
                ycs_menu_draw();
            } else {
                uint8_t was_hdmi = ycs_menu_hdmi_active();
                if (event == YCS_BUTTON_PA0_SHORT &&
                    ycs_menu_connector_state() < 3U) {
                    retest_requested = 1U;
                }
                ycs_menu_handle(event);
                if (ycs_menu_take_update_request() != 0U &&
                    enter_usb_update_mode() == 0U) {
                    ycs_menu_update_failed();
                }
                if (!was_hdmi && ycs_menu_hdmi_active()) {
                    previous_connector = YCS_CONNECTOR_NONE;
                }
                ycs_timer_set_shutdown_minutes(ycs_menu_shutdown_minutes());
            }
        }
        if (ycs_timer_take_telemetry() != 0U && telemetry_enabled &&
            ycs_menu_monitor_active()) {
            send_monitor_sample();
        }
    }
}
