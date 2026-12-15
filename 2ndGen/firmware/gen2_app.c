/* Offline standalone integration candidate for the second-generation board.
 * The resident bootloader is not included and must remain below 0x5000.
 * Hardware behavior has not yet been validated on a physical tester. */
#include "board_gpio.h"
#include "battery.h"
#include "buzzer.h"
#include "clock_tree.h"
#include "hdmi_page.h"
#include "key_actions.h"
#include "keys.h"
#include "lcd_draw.h"
#include "lcd_hardware.h"
#include "lcd_text.h"
#include "lightning_page.h"
#include "ota_efm_hc32.h"
#include "ota_runtime.h"
#include "presence.h"
#include "scan_adc.h"
#include "scan_gpio.h"
#include "scan_scheduler.h"
#include "summary_page.h"
#include "test_flow.h"
#include "timer4_tick.h"
#include "type_c_page.h"
#include "usart3_link.h"
#include "usart3_startup.h"

#define APP_POLL_LIMIT 1000000u
#define APP_CORE_CLOCK_HZ 168000000u
#define APP_PCLK1_HZ 84000000u
#define APP_BATTERY_INPUT_B 0x40053810u

enum {
    APP_PAGE_WAIT = 0u,
    APP_PAGE_TESTING = 1u,
    APP_PAGE_TYPEC = 2u,
    APP_PAGE_HDMI = 3u,
    APP_PAGE_HDMI_RAW = 4u,
    APP_PAGE_LIGHTNING = 5u,
    APP_PAGE_SUMMARY = 6u
};

static volatile uint32_t app_tick;
static Gen2Key app_keys[3];
static Gen2KeyActions app_actions;
static Gen2Presence app_presence;
static ScanScheduler app_scheduler;
static ScanTypeCState app_typec;
static ScanLightningState app_lightning;
static Timer4Bus app_timer_bus;
static ScanGpioBus app_gpio_bus;
static OtaEfmBus app_efm_bus;
static OtaRuntime app_ota_runtime;
static OtaUsartBus app_usart_bus;
static OtaUsart3Link app_usart_link;
static Gen2Buzzer app_buzzer;
static Gen2Battery app_battery;
static uint8_t app_summary_mode;

void TIMER4_IRQHandler(void)
{
    (void)timer4_tick_service_keys(&app_timer_bus, &app_tick,
                                   &app_gpio_bus, app_keys);
}

void USART3_IRQHandler(void)
{
    (void)ota_usart3_service(&app_usart_link);
}

void TIMERA_IRQHandler(void)
{
    (void)gen2_buzzer_irq(&app_timer_bus, &app_gpio_bus, &app_buzzer);
}

static void stop_on_setup_error(void)
{
    /* The clock or serial link could not start, so recovery cannot be
     * claimed here. Keep the board powered for external debugging. */
    for (;;) {
        __asm__ volatile("nop");
    }
}

static void wait_for_uart_recovery(void)
{
    /* Entered only after the OTA runtime and USART IRQ are live. A failed
     * ADC, LCD, or TIMER4 setup leaves the updater reachable. */
    for (;;) {
        __asm__ volatile("wfi");
    }
}

static int draw_simple(const Gen2LcdTransport *lcd,
                       const char *title, const char *message)
{
    return gen2_lcd_fill_rect(lcd, 0u, 0u, 240u, 284u, 0xffffu,
                              0u, APP_POLL_LIMIT) &&
           gen2_lcd_draw_text(lcd, 28u, 20u, title, 24u, 24u,
                              0x0b95u, 0xffffu, 0u, 0u,
                              APP_POLL_LIMIT) &&
           gen2_lcd_draw_text(lcd, 20u, 94u, message, 28u, 16u,
                              0x0000u, 0xffffu, 0u, 0u,
                              APP_POLL_LIMIT);
}

static int refresh_battery_icon(const Gen2LcdTransport *lcd, uint8_t level)
{
    if (level > 4u)
        return 1;
    if (!gen2_lcd_fill_rect(lcd, 30u, 7u, 25u, 15u, 0x07e0u,
                            0u, APP_POLL_LIMIT) ||
        !gen2_lcd_fill_rect(lcd, 32u, 9u, 21u, 11u, 0xffffu,
                            0u, APP_POLL_LIMIT))
        return 0;
    if (level == 4u)
        return 1;
    const uint16_t color = level == 0u ? 0xf800u :
                           level == 1u ? 0xfc07u : 0x07e0u;
    for (uint8_t bar = 0u; bar <= level; ++bar) {
        if (!gen2_lcd_fill_rect(lcd, (uint16_t)(33u + bar * 5u),
                                10u, 4u, 9u, color, 0u, APP_POLL_LIMIT))
            return 0;
    }
    return 1;
}

static int draw_page(const Gen2LcdTransport *lcd, uint8_t page)
{
    switch (page) {
    case APP_PAGE_WAIT:
        return draw_simple(lcd, "FixMY Repairs", "Connect a port to test");
    case APP_PAGE_TESTING:
        return draw_simple(lcd, "FixMY Repairs", "Testing...");
    case APP_PAGE_TYPEC:
        return gen2_type_c_page_draw(lcd, &app_typec,
                                     app_battery.level, 0u,
                                     APP_POLL_LIMIT);
    case APP_PAGE_HDMI:
        return gen2_hdmi_pin_page_draw(lcd, &app_typec, 0u,
                                       APP_POLL_LIMIT);
    case APP_PAGE_HDMI_RAW:
        return gen2_hdmi_page_draw(lcd, &app_typec, 1u, 0u,
                                   APP_POLL_LIMIT);
    case APP_PAGE_LIGHTNING:
        return gen2_lightning_page_draw(lcd, &app_lightning,
                                        app_battery.level, 0u,
                                        APP_POLL_LIMIT);
    case APP_PAGE_SUMMARY:
        return gen2_summary_page_draw(lcd, &app_typec, &app_lightning,
                                       app_summary_mode, 0u,
                                       APP_POLL_LIMIT);
    default:
        return 0;
    }
}

static void start_typec(void)
{
    app_typec.capture_count = 0u;
    app_typec.active = 1u;
}

static void start_lightning(void)
{
    app_lightning.capture_count = 0u;
    app_lightning.active = 1u;
}

static void capture_completed_sweep(void)
{
    for (unsigned slot = 0u; slot < 20u; ++slot)
        app_typec.latest[slot] = app_scheduler.latest[slot];
    for (unsigned slot = 0u; slot < 7u; ++slot)
        app_lightning.latest[slot] = app_scheduler.lightning_latest[slot];
    scan_capture_type_c(&app_typec);
    scan_capture_lightning(&app_lightning);
}

static void handle_keys(uint8_t *page, uint8_t *selected_typec,
                        uint8_t *dirty)
{
    for (unsigned key = 0u; key < 3u; ++key) {
        const uint8_t event = gen2_key_consume(&app_keys[key]);
        if (event == 0u)
            continue;
        /* PA1 long press cycles the custom Type-C/HDMI views, then reaches
         * the stock-style summary. From summary it returns to the result. */
        if (key == 1u && event == 2u &&
            (*page == APP_PAGE_TYPEC || *page == APP_PAGE_HDMI ||
             *page == APP_PAGE_HDMI_RAW)) {
            *page = *page == APP_PAGE_TYPEC ? APP_PAGE_HDMI :
                    *page == APP_PAGE_HDMI ? APP_PAGE_HDMI_RAW :
                    APP_PAGE_SUMMARY;
            *selected_typec = *page == APP_PAGE_SUMMARY ? APP_PAGE_TYPEC :
                              *page;
            if (*page == APP_PAGE_SUMMARY)
                app_summary_mode = GEN2_SUMMARY_TYPEC;
            *dirty = 1u;
            continue;
        }
        gen2_key_action(&app_actions, key, event);
    }
    if (app_actions.page_request == GEN2_PAGE_TESTING) {
        *page = APP_PAGE_TESTING;
        *dirty = 1u;
        app_actions.page_request = GEN2_NO_REQUEST;
    }
}

static void handle_presence(uint8_t *page, uint8_t *selected_typec,
                            uint8_t *dirty)
{
    const Gen2PresenceEvent event = gen2_presence_poll(
        &app_presence, app_scheduler.latest,
        app_scheduler.lightning_latest);
    if (event == GEN2_TYPEC_INSERTED) {
        app_actions.task[1] = 1u;
        *selected_typec = APP_PAGE_TYPEC;
        *page = APP_PAGE_TESTING;
        *dirty = 1u;
    } else if (event == GEN2_LIGHTNING_INSERTED) {
        app_actions.task[2] = 1u;
        *page = APP_PAGE_TESTING;
        *dirty = 1u;
    }
    /* Removal deliberately retains the last result until a new test. */
}

static void shutdown_board(void) __attribute__((noreturn));

static void shutdown_board(void)
{
    (void)gen2_board_power_release(&app_gpio_bus);
    /* Stock waits for PA0 to be stably high after releasing PB1/PB2,
     * then requests a reset if the latch stayed powered. */
    for (;;) {
        if (gen2_board_button_high(&app_gpio_bus) == 1) {
            for (volatile uint32_t delay = 0u; delay < 168000u;
                 ++delay)
                __asm__ volatile("nop");
            if (gen2_board_button_high(&app_gpio_bus) == 1)
                ota_hc32_system_reset(0);
        }
    }
}

static void handle_flow(uint8_t *page, uint8_t selected_typec,
                        uint8_t *dirty)
{
    Gen2FlowOutput output;
    const uint8_t summary_visible = *page == APP_PAGE_SUMMARY;
    gen2_test_flow_poll(&app_actions, app_lightning.active,
                        app_typec.active, summary_visible, &output);
    if (output.start_typec) {
        start_typec();
        gen2_buzzer_start(&app_buzzer, app_tick, 300u);
        *page = APP_PAGE_TESTING;
        *dirty = 1u;
    }
    if (output.start_lightning) {
        start_lightning();
        gen2_buzzer_start(&app_buzzer, app_tick, 300u);
        *page = APP_PAGE_TESTING;
        *dirty = 1u;
    }
    if (output.page_request == GEN2_PAGE_TYPEC_RESULT) {
        app_summary_mode = GEN2_SUMMARY_TYPEC;
        *page = selected_typec;
        *dirty = 1u;
    } else if (output.page_request == GEN2_PAGE_LIGHTNING_RESULT) {
        app_summary_mode = GEN2_SUMMARY_LIGHTNING;
        *page = APP_PAGE_LIGHTNING;
        *dirty = 1u;
    } else if (output.page_request == GEN2_PAGE_SUMMARY) {
        app_summary_mode = app_actions.task[0] ==
            GEN2_FLOW_LIGHTNING_RESULT ? GEN2_SUMMARY_LIGHTNING :
            GEN2_SUMMARY_TYPEC;
        *page = APP_PAGE_SUMMARY;
        *dirty = 1u;
    }
    if (output.shutdown_request)
        shutdown_board();
}

void gen2_main(void)
{
    const Gen2ClockBus clock_bus = gen2_clock_direct_bus();
    app_gpio_bus = scan_gpio_direct_bus();
    const ScanAdcBus adc_bus = scan_adc_direct_bus();
    app_timer_bus = timer4_direct_bus();
    Gen2LcdHardware lcd = gen2_lcd_hardware_direct(APP_CORE_CLOCK_HZ,
                                                   APP_POLL_LIMIT);
    const Gen2Usart3StartupBus usart_startup =
        gen2_usart3_direct_startup_bus();

    if (!gen2_clock_prepare(&clock_bus, APP_POLL_LIMIT) ||
        !gen2_board_gpio_early(&app_gpio_bus) ||
        !gen2_board_gpio_task_start(&app_gpio_bus))
        stop_on_setup_error();
    if (!gen2_usart3_prepare(&usart_startup, APP_PCLK1_HZ))
        stop_on_setup_error();

    app_efm_bus = ota_hc32_direct_bus();
    const OtaFlashOps flash = ota_hc32_flash_ops(&app_efm_bus);
    ota_runtime_init(&app_ota_runtime, &flash,
                     (const uint8_t *)(uintptr_t)OTA_STAGE_BASE);
    app_usart_bus = ota_usart3_direct_bus(ota_hc32_system_reset, 0);
    app_usart_link.runtime = &app_ota_runtime;
    app_usart_link.bus = &app_usart_bus;
    gen2_usart3_enable_rx_irq(&usart_startup);
    __asm__ volatile("cpsie i" ::: "memory");

    gen2_keys_init(app_keys);
    gen2_key_actions_init(&app_actions);
    if (!gen2_keys_gpio_prepare(&app_gpio_bus) ||
        !scan_scheduler_prepare(&app_scheduler, &adc_bus, &app_gpio_bus,
                                0u, APP_POLL_LIMIT) ||
        !gen2_lcd_hardware_initialize(&lcd, 0u))
        wait_for_uart_recovery();
    (void)gen2_buzzer_prepare(&app_timer_bus, &app_gpio_bus);
    gen2_battery_init(&app_battery, app_scheduler.adc[3], 0u);

    for (unsigned slot = 0u; slot < 20u; ++slot) {
        app_typec.averages[slot] = 3.3f;
        app_typec.states[slot] = 2u;
    }
    for (unsigned slot = 0u; slot < 7u; ++slot) {
        app_lightning.averages[slot] = 3.3f;
        app_lightning.states[slot] = 2u;
    }
    app_summary_mode = GEN2_SUMMARY_READY;
    if (!draw_page(&lcd.transport, APP_PAGE_SUMMARY) ||
        !timer4_tick_prepare(&app_timer_bus))
        wait_for_uart_recovery();

    uint32_t last_tick = 0u;
    uint32_t last_flow_tick = 0u;
    uint8_t page = APP_PAGE_SUMMARY;
    uint8_t selected_typec = APP_PAGE_TYPEC;
    uint8_t dirty = 0u;
    for (;;) {
        const uint32_t now = app_tick;
        if (now == last_tick) {
            __asm__ volatile("wfi");
            continue;
        }
        last_tick = now;
        gen2_buzzer_poll(&app_buzzer, now);
        const uint8_t previous_position = app_scheduler.position;
        const int scan_events = scan_scheduler_poll(
            &app_scheduler, &adc_bus, &app_gpio_bus, now,
            APP_POLL_LIMIT);
        if ((scan_events & 2) != 0 && previous_position == 20u &&
            app_scheduler.position == 1u)
            capture_completed_sweep();
        handle_keys(&page, &selected_typec, &dirty);
        if ((uint32_t)(now - last_flow_tick) >= 10u) {
            last_flow_tick = now;
            handle_presence(&page, &selected_typec, &dirty);
            handle_flow(&page, selected_typec, &dirty);
        }
        const int battery_changed = gen2_battery_poll(
                &app_battery, app_scheduler.adc[3],
                (uint8_t)((app_gpio_bus.read16(APP_BATTERY_INPUT_B,
                                               app_gpio_bus.context) &
                           0x400u) == 0u), now);
        if (app_battery.shutdown_requested != 0u)
            shutdown_board();
        if (battery_changed &&
            (page == APP_PAGE_TYPEC || page == APP_PAGE_LIGHTNING) &&
            !dirty)
            (void)refresh_battery_icon(&lcd.transport, app_battery.level);
        if (dirty) {
            (void)draw_page(&lcd.transport, page);
            dirty = 0u;
        }
    }
}
