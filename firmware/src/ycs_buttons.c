/* Reconstructed from firmware 0x1573C and 0x15774.
 * The original polls active-low inputs with 10 ms intervals. */

#include "ycs_buttons.h"

#include "hc32_ll_gpio.h"
#include "hc32_ll_utility.h"

static uint8_t secondary_long_latched;

void ycs_buttons_init(void)
{
    stc_gpio_init_t config;
    (void)GPIO_StructInit(&config);
    config.u16PinState = PIN_STAT_SET;
    config.u16PinDir = PIN_DIR_IN;
    config.u16PullUp = PIN_PU_ON;
    (void)GPIO_Init(GPIO_PORT_A, GPIO_PIN_00 | GPIO_PIN_01, &config);
    (void)GPIO_Init(GPIO_PORT_B, GPIO_PIN_00 | GPIO_PIN_10, &config);
}

/* -1 means a long press was already reported and the latch must be kept. */
static int poll_secondary(uint8_t port, uint16_t pin,
                          ycs_button_event_t event)
{
    uint16_t ticks = 0;
    if (GPIO_ReadInputPins(port, pin) != PIN_RESET) {
        return YCS_BUTTON_NONE;
    }
    while (GPIO_ReadInputPins(port, pin) == PIN_RESET) {
        if (secondary_long_latched != 0) {
            return -1;
        }
        ++ticks;
        DDL_DelayMS(10);
        if (ticks > 80) {
            secondary_long_latched = 1;
            return event;
        }
    }
    return ticks > 3 ? event : YCS_BUTTON_NONE;
}

ycs_button_event_t ycs_buttons_poll(void)
{
    uint16_t ticks = 0;
    if (GPIO_ReadInputPins(GPIO_PORT_A, GPIO_PIN_00) == PIN_RESET) {
        if (GPIO_ReadInputPins(GPIO_PORT_A, GPIO_PIN_00) == PIN_RESET) {
            while (GPIO_ReadInputPins(GPIO_PORT_A, GPIO_PIN_00) == PIN_RESET) {
                ++ticks;
                DDL_DelayMS(10);
                if (ticks > 80) {
                    return YCS_BUTTON_PA0_LONG;
                }
            }
            if (ticks > 3) {
                return YCS_BUTTON_PA0_SHORT;
            }
        }
    } else if (GPIO_ReadInputPins(GPIO_PORT_A, GPIO_PIN_01) == PIN_RESET) {
        int result = poll_secondary(GPIO_PORT_A, GPIO_PIN_01, YCS_BUTTON_PA1);
        if (result < 0) {
            return YCS_BUTTON_NONE;
        }
        if (result != YCS_BUTTON_NONE) {
            return (ycs_button_event_t)result;
        }
    } else if (GPIO_ReadInputPins(GPIO_PORT_B, GPIO_PIN_00) == PIN_RESET) {
        int result = poll_secondary(GPIO_PORT_B, GPIO_PIN_00, YCS_BUTTON_PB0);
        if (result < 0) {
            return YCS_BUTTON_NONE;
        }
        if (result != YCS_BUTTON_NONE) {
            return (ycs_button_event_t)result;
        }
    }
    secondary_long_latched = 0;
    return YCS_BUTTON_NONE;
}
