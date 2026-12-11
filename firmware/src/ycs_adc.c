/* Reconstructed from image functions 0xFABC, 0xFC34, 0xFBC4, 0xF9FC,
 * and 0x130BC. Each setup phase is exposed separately because their
 * application timing differs. */
#include "ycs_adc.h"
#include "hc32_ll_adc.h"
#include "hc32_ll_clk.h"
#include "hc32_ll_fcg.h"
#include "hc32_ll_gpio.h"

_Static_assert((CLK_BUS_PCLK2 | CLK_BUS_PCLK4) == 0x70700u,
               "ADC clock bus mask must match the original image");
_Static_assert((CLK_PCLK2_DIV8 | CLK_PCLK4_DIV2) == 0x10300u,
               "ADC clock dividers must match the original image");
_Static_assert(ADC_AVG_CNT8 == 0x200u,
               "ADC averaging count must match the original image");

static void adc_clock_setup(void)
{
    CLK_SetClockDiv(CLK_BUS_PCLK2 | CLK_BUS_PCLK4,
                    CLK_PCLK2_DIV8 | CLK_PCLK4_DIV2);
    CLK_SetPeriClockSrc(CLK_PERIPHCLK_PCLK);
}

static void analog_pins(uint8_t port, uint16_t pins)
{
    stc_gpio_init_t gpio;
    (void)GPIO_StructInit(&gpio);
    gpio.u16PinAttr = PIN_ATTR_ANALOG;
    (void)GPIO_Init(port, pins, &gpio);
}

static void adc_reinit(void)
{
    stc_adc_init_t adc;
    FCG_Fcg3PeriphClockCmd(FCG3_PERIPH_ADC1, ENABLE);
    (void)ADC_StructInit(&adc);
    (void)ADC_Init(CM_ADC1, &adc);
}

void ycs_adc_init_main_inputs(void)
{
    static const uint8_t enabled[] = {3, 7, 6, 2, 4, 11, 12};
    static const uint8_t sampled[] = {3, 4, 2, 7, 6, 10, 11, 12, 13};
    unsigned int i;
    adc_clock_setup();
    analog_pins(GPIO_PORT_A, GPIO_PIN_02 | GPIO_PIN_03 | GPIO_PIN_04 |
                             GPIO_PIN_06 | GPIO_PIN_07);
    analog_pins(GPIO_PORT_C, GPIO_PIN_01 | GPIO_PIN_02);
    adc_reinit();
    for (i = 0; i < sizeof(enabled); ++i) {
        ADC_ChCmd(CM_ADC1, ADC_SEQ_A, enabled[i], ENABLE);
    }
    for (i = 0; i < sizeof(sampled); ++i) {
        ADC_SetSampleTime(CM_ADC1, sampled[i], 0x80u);
    }
}

void ycs_adc_init_channel5(void)
{
    adc_clock_setup();
    analog_pins(GPIO_PORT_A, GPIO_PIN_05);
    adc_reinit();
    ADC_SetSampleTime(CM_ADC1, ADC_CH5, 0x80u);
}

void ycs_adc_enable_averaging(void)
{
    static const uint8_t averaged[] = {5, 3, 7, 2, 6, 4, 11, 12};
    unsigned int i;
    ADC_ConvDataAverageConfig(CM_ADC1, ADC_AVG_CNT8);
    for (i = 0; i < sizeof(averaged); ++i) {
        ADC_ConvDataAverageChCmd(CM_ADC1, averaged[i], ENABLE);
    }
    ADC_ChCmd(CM_ADC1, ADC_SEQ_A, ADC_CH5, ENABLE);
}

void ycs_adc_init_detection_inputs(uint8_t state_byte)
{
    static uint8_t pullup_latch;
    if (state_byte < 3u && pullup_latch == 0u) {
        stc_gpio_init_t gpio;
        (void)GPIO_StructInit(&gpio);
        gpio.u16PinState = PIN_RESET;
        gpio.u16PinDir = PIN_DIR_IN;
        gpio.u16PullUp = PIN_PU_ON;
        (void)GPIO_Init(GPIO_PORT_C, GPIO_PIN_00 | GPIO_PIN_03, &gpio);
        pullup_latch = 1u;
    } else {
        pullup_latch = 0u;
    }
    adc_clock_setup();
    analog_pins(GPIO_PORT_C, GPIO_PIN_00 | GPIO_PIN_03);
    adc_reinit();
    ADC_ChCmd(CM_ADC1, ADC_SEQ_A, ADC_CH10, ENABLE);
    ADC_ChCmd(CM_ADC1, ADC_SEQ_A, ADC_CH13, ENABLE);
    ADC_SetSampleTime(CM_ADC1, ADC_CH10, 0x80u);
    ADC_SetSampleTime(CM_ADC1, ADC_CH13, 0x80u);
}

uint8_t ycs_adc_try_read(uint8_t channel, uint16_t *value)
{
    uint32_t count = 0;
    uint8_t completed = 0;
    unsigned int attempt;
    if (value == 0) {
        return 0U;
    }
    for (attempt = 0; attempt < 2u; ++attempt) {
        ADC_Start(CM_ADC1);
        do {
            if (ADC_GetStatus(CM_ADC1, ADC_FLAG_EOCA) == SET) {
                ADC_ClearStatus(CM_ADC1, ADC_FLAG_EOCA);
                completed = 1;
                break;
            }
        } while (count++ < 1000u);
    }
    if (completed != 0) {
        *value = ADC_GetValue(CM_ADC1, channel);
        return 1U;
    }
    ADC_Stop(CM_ADC1);
    return 0U;
}

uint16_t ycs_adc_read(uint8_t channel)
{
    uint16_t value = 0U;
    (void)ycs_adc_try_read(channel, &value);
    return value;
}

uint16_t ycs_adc_centivolts(uint16_t raw)
{
    return (uint16_t)(((uint32_t)raw * 330U + 2048U) / 4096U);
}
