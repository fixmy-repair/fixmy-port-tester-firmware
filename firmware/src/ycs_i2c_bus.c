/* Reconstructed from application routine 0x166A4. */

#include "ycs_i2c_bus.h"

#include "hc32_ll_fcg.h"
#include "hc32_ll_gpio.h"
#include "hc32_ll_i2c.h"

int32_t ycs_i2c_bus_init(void)
{
    stc_i2c_init_t config;
    float32_t baud_error;

    GPIO_SetFunc(GPIO_PORT_C, GPIO_PIN_06, 49U);
    GPIO_SetFunc(GPIO_PORT_C, GPIO_PIN_07, 48U);
    FCG_Fcg1PeriphClockCmd(FCG1_PERIPH_I2C3, ENABLE);
    I2C_DeInit(CM_I2C3);
    (void)I2C_StructInit(&config);
    config.u32ClockDiv = I2C_CLK_DIV2;
    config.u32Baudrate = 400000UL;
    config.u32SclTime = 3UL;
    int32_t result = I2C_Init(CM_I2C3, &config, &baud_error);
    I2C_BusWaitCmd(CM_I2C3, ENABLE);
    return result;
}
