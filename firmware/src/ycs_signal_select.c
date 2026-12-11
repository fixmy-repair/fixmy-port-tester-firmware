/* Recovered from image 0x1D058, 0x1D114, and 0x1C708. */
#include "ycs_signal_select.h"
#include "hc32_ll_gpio.h"

static uint8_t monitor_mode;
static uint8_t voltage_hold;
static uint8_t current_hold;

void ycs_signal_select_init(void)
{
    stc_gpio_init_t gpio;
    (void)GPIO_StructInit(&gpio);
    gpio.u16PinDir = PIN_DIR_OUT;
    (void)GPIO_Init(GPIO_PORT_C, GPIO_PIN_10, &gpio);
    (void)GPIO_Init(GPIO_PORT_C, GPIO_PIN_11, &gpio);
    (void)GPIO_Init(GPIO_PORT_C, GPIO_PIN_12, &gpio);
}

void ycs_select_channel(uint8_t channel)
{
    if (channel > 7u) {
        return;
    }
    if (channel & 4u) { GPIO_SetPins(GPIO_PORT_C, GPIO_PIN_15); }
    else { GPIO_ResetPins(GPIO_PORT_C, GPIO_PIN_15); }
    if (channel & 2u) { GPIO_SetPins(GPIO_PORT_C, GPIO_PIN_14); }
    else { GPIO_ResetPins(GPIO_PORT_C, GPIO_PIN_14); }
    if (channel & 1u) { GPIO_SetPins(GPIO_PORT_C, GPIO_PIN_13); }
    else { GPIO_ResetPins(GPIO_PORT_C, GPIO_PIN_13); }
}

void ycs_select_mode(uint8_t mode)
{
    GPIO_ResetPins(GPIO_PORT_C, GPIO_PIN_12);
    if (mode > 3u) {
        GPIO_SetPins(GPIO_PORT_C, GPIO_PIN_12);
        return;
    }
    if (mode & 2u) { GPIO_SetPins(GPIO_PORT_C, GPIO_PIN_10); }
    else { GPIO_ResetPins(GPIO_PORT_C, GPIO_PIN_10); }
    if (mode & 1u) { GPIO_SetPins(GPIO_PORT_C, GPIO_PIN_11); }
    else { GPIO_ResetPins(GPIO_PORT_C, GPIO_PIN_11); }
}

void ycs_signal_path_init(void)
{
    stc_gpio_init_t gpio;
    (void)GPIO_StructInit(&gpio);
    gpio.u16PinState = PIN_SET;
    gpio.u16PinDir = PIN_DIR_OUT;
    (void)GPIO_Init(GPIO_PORT_B, GPIO_PIN_02, &gpio);
    (void)GPIO_Init(GPIO_PORT_C, GPIO_PIN_05 | GPIO_PIN_09, &gpio);
    GPIO_ResetPins(GPIO_PORT_C, GPIO_PIN_05);
    GPIO_ResetPins(GPIO_PORT_C, GPIO_PIN_09);
    GPIO_ResetPins(GPIO_PORT_B, GPIO_PIN_02);
}

void ycs_signal_path_set_monitor(uint8_t monitor)
{
    if (monitor != 0U) {
        GPIO_SetPins(GPIO_PORT_C, GPIO_PIN_05);
        GPIO_SetPins(GPIO_PORT_C, GPIO_PIN_09);
        GPIO_SetPins(GPIO_PORT_B, GPIO_PIN_02);
    } else {
        GPIO_ResetPins(GPIO_PORT_C, GPIO_PIN_05);
        GPIO_ResetPins(GPIO_PORT_C, GPIO_PIN_09);
        GPIO_ResetPins(GPIO_PORT_B, GPIO_PIN_02);
    }
}

void ycs_monitor_mode_before_sample(void)
{
    if (voltage_hold != 1U && current_hold != 1U) {
        monitor_mode = monitor_mode == 0U ? 1U : 0U;
        ycs_select_mode(monitor_mode);
    }
}

void ycs_monitor_mode_after_sample(float bus_volts, float current_amps)
{
    voltage_hold = bus_volts > 6.0f ? 1U : 0U;
    /* 0x134AE compares a float promoted to double with binary double 0.1. */
    if ((double)current_amps <= 0.1) {
        current_hold = 0U;
        voltage_hold = 0U;
    } else if (current_amps > 1.0f) {
        current_hold = 1U;
    }
}
