/* Reconstructed from application routines 0x170C0, 0x10812,
 * 0x107E4, and 0x172BC. */
#include "ycs_power.h"
#include "hc32_ll_gpio.h"
#include "hc32_ll_utility.h"

void ycs_power_init(void)
{
    stc_gpio_init_t config;
    (void)GPIO_StructInit(&config);
    config.u16PinState = PIN_STAT_SET;
    config.u16PinDir = PIN_DIR_OUT;
    (void)GPIO_Init(GPIO_PORT_B, GPIO_PIN_01, &config);
    GPIO_SetPins(GPIO_PORT_B, GPIO_PIN_01);

    (void)GPIO_StructInit(&config);
    config.u16PinState = PIN_STAT_RST;
    config.u16PinDir = PIN_DIR_OUT;
    (void)GPIO_Init(GPIO_PORT_D, GPIO_PIN_02, &config);
    GPIO_ResetPins(GPIO_PORT_D, GPIO_PIN_02);
}

void ycs_power_beep(void)
{
    uint16_t pulse;
    for (pulse = 0U; pulse < 500U; ++pulse) {
        GPIO_SetPins(GPIO_PORT_D, GPIO_PIN_02);
        DDL_DelayUS(125U);
        GPIO_ResetPins(GPIO_PORT_D, GPIO_PIN_02);
        DDL_DelayUS(125U);
    }
}

void ycs_power_off(void)
{
    ycs_power_beep();
    GPIO_ResetPins(GPIO_PORT_B, GPIO_PIN_01);
}
