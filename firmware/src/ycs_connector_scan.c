/* Connector drive and ADC sequence recovered from 0x11870 and 0x1D454.
 * External switching and drive voltage remain unverified on the live board. */
#include "ycs_connector_scan.h"
#include "ycs_adc.h"
#include "ycs_signal_select.h"
#include "hc32_ll_adc.h"
#include "hc32_ll_gpio.h"
#include "hc32_ll_utility.h"

#define TYPE_C_DRIVE_A GPIO_PIN_08
#define TYPE_C_DRIVE_B GPIO_PIN_15
#define LIGHTNING_DRIVE GPIO_PIN_14

/* Reduced settling delays are an experimental profile. Set this to 0 for
 * the stock-derived timings if live comparisons show unstable readings. */
#ifndef YCS_FAST_SCAN_TIMING
#define YCS_FAST_SCAN_TIMING 1
#endif
#if YCS_FAST_SCAN_TIMING
#define SCAN_START_MS 250U
#define SCAN_SWITCH_MS 200U
#define SCAN_CHANNEL_MS 25U
#define SCAN_AUX_MS 50U
#define DETECT_ACTIVITY_SETTLE_MS 3U
#else
#define SCAN_START_MS 500U
#define SCAN_SWITCH_MS 400U
#define SCAN_CHANNEL_MS 50U
#define SCAN_AUX_MS 100U
#define DETECT_ACTIVITY_SETTLE_MS 5U
#endif

static float raw_millivolts(uint16_t raw)
{
    /* Original 0x1D454 multiplies, divides, then multiplies as separate
     * float operations; preserve that rounding order near display cutoffs. */
    return ((float)raw * 3.3f / 4096.0f) * 1000.0f;
}

void ycs_connector_scan_init(void)
{
    stc_gpio_init_t gpio;
    (void)GPIO_StructInit(&gpio);
    gpio.u16PinState = PIN_RESET;
    gpio.u16PinDir = PIN_DIR_OUT;
    (void)GPIO_Init(GPIO_PORT_A, TYPE_C_DRIVE_A, &gpio);
    (void)GPIO_Init(GPIO_PORT_B, TYPE_C_DRIVE_B, &gpio);
    (void)GPIO_Init(GPIO_PORT_B, LIGHTNING_DRIVE, &gpio);
    (void)GPIO_Init(GPIO_PORT_C, GPIO_PIN_12, &gpio);
    (void)GPIO_Init(GPIO_PORT_C, GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15,
                    &gpio);
    GPIO_SetPins(GPIO_PORT_B, LIGHTNING_DRIVE);
    GPIO_SetPins(GPIO_PORT_A, TYPE_C_DRIVE_A);
    GPIO_SetPins(GPIO_PORT_B, TYPE_C_DRIVE_B);
    GPIO_SetPins(GPIO_PORT_C, GPIO_PIN_12);
}

typedef struct {
    uint8_t lightning;
    uint8_t type_c;
    uint8_t strong_contact;
} detection_counts_t;

static detection_counts_t collect_detection_counts(uint8_t state,
                                                   uint8_t settle_ms)
{
    detection_counts_t counts = {0U, 0U, 0U};
    if (state >= 3U) {
        return counts;
    }
    GPIO_ResetPins(GPIO_PORT_B, LIGHTNING_DRIVE);
    for (uint8_t channel = 0U; channel < 7U; ++channel) {
        ADC_Stop(CM_ADC1);
        ycs_select_channel(channel);
        DDL_DelayMS(settle_ms);
        ADC_Start(CM_ADC1);
        DDL_DelayMS(settle_ms);
        uint16_t raw = ycs_adc_read(7U);
        if (raw < 4000U) {
            ++counts.lightning;
        }
        if (raw < 3000U) {
            ++counts.strong_contact;
        }
    }
    GPIO_SetPins(GPIO_PORT_B, LIGHTNING_DRIVE);
    GPIO_ResetPins(GPIO_PORT_A, TYPE_C_DRIVE_A);
    for (uint8_t channel = 0U; channel < 7U; ++channel) {
        ADC_Stop(CM_ADC1);
        ycs_select_channel(channel);
        DDL_DelayMS(settle_ms);
        ADC_Start(CM_ADC1);
        DDL_DelayMS(settle_ms);
        uint16_t raw = ycs_adc_read(6U);
        if (raw < 4000U) {
            ++counts.type_c;
        }
        if (raw < 3000U) {
            ++counts.strong_contact;
        }
    }
    GPIO_SetPins(GPIO_PORT_A, TYPE_C_DRIVE_A);
    GPIO_ResetPins(GPIO_PORT_B, TYPE_C_DRIVE_B);
    for (uint8_t channel = 0U; channel < 7U; ++channel) {
        ADC_Stop(CM_ADC1);
        ycs_select_channel(channel);
        DDL_DelayMS(settle_ms);
        ADC_Start(CM_ADC1);
        DDL_DelayMS(settle_ms);
        uint16_t raw = ycs_adc_read(6U);
        if (raw < 4000U) {
            ++counts.type_c;
        }
        if (raw < 3000U) {
            ++counts.strong_contact;
        }
    }
    GPIO_SetPins(GPIO_PORT_B, TYPE_C_DRIVE_B);
    return counts;
}

static ycs_connector_kind_t classify_original(detection_counts_t counts)
{
    if (counts.lightning >= 4U && counts.type_c <= 1U) {
        return YCS_CONNECTOR_LIGHTNING;
    }
    if (counts.lightning < 4U && counts.type_c > 7U) {
        return YCS_CONNECTOR_TYPE_C;
    }
    return YCS_CONNECTOR_NONE;
}

ycs_connector_kind_t ycs_connector_detect(uint8_t state)
{
    return classify_original(collect_detection_counts(state, 5U));
}

ycs_connector_kind_t ycs_connector_detect_activity(uint8_t state)
{
    detection_counts_t counts = collect_detection_counts(
        state, DETECT_ACTIVITY_SETTLE_MS);
    ycs_connector_kind_t original = classify_original(counts);
    if (original != YCS_CONNECTOR_NONE || counts.strong_contact == 0U) {
        return original;
    }
    return state == 1U ? YCS_CONNECTOR_TYPE_C :
           state == 2U ? YCS_CONNECTOR_LIGHTNING : YCS_CONNECTOR_NONE;
}

void ycs_connector_scan_type_c(ycs_type_c_scan_t *out)
{
    if (out == 0) {
        return;
    }
    for (uint8_t i = 0U; i < 19U; ++i) {
        out->millivolts[i] = 0.0f;
    }
    GPIO_ResetPins(GPIO_PORT_A, TYPE_C_DRIVE_A);
    DDL_DelayMS(SCAN_START_MS);
    for (uint8_t channel = 0U; channel < 7U; ++channel) {
        ycs_select_channel(channel);
        DDL_DelayMS(SCAN_CHANNEL_MS);
        out->millivolts[channel] = raw_millivolts(ycs_adc_read(6U));
    }
    GPIO_SetPins(GPIO_PORT_A, TYPE_C_DRIVE_A);
    GPIO_ResetPins(GPIO_PORT_B, TYPE_C_DRIVE_B);
    DDL_DelayMS(SCAN_SWITCH_MS);
    for (uint8_t channel = 0U; channel < 7U; ++channel) {
        ycs_select_channel(channel);
        DDL_DelayMS(SCAN_CHANNEL_MS);
        out->millivolts[channel + 8U] = raw_millivolts(ycs_adc_read(6U));
    }
    GPIO_SetPins(GPIO_PORT_B, TYPE_C_DRIVE_B);
    GPIO_ResetPins(GPIO_PORT_B, LIGHTNING_DRIVE);
    DDL_DelayMS(SCAN_SWITCH_MS);
    ycs_select_channel(3U);
    DDL_DelayMS(SCAN_AUX_MS);
    out->millivolts[16] = raw_millivolts(ycs_adc_read(6U));
    ycs_select_channel(6U);
    DDL_DelayMS(SCAN_AUX_MS);
    out->millivolts[17] = raw_millivolts(ycs_adc_read(6U));
    float total = 0.0f;
    for (uint8_t i = 0U; i < 4U; ++i) {
        ycs_select_channel(2U);
        DDL_DelayMS(SCAN_CHANNEL_MS);
        total += raw_millivolts(ycs_adc_read(6U));
        (void)ycs_adc_read(7U);
    }
    /* Original 0x1D640-0x1D692 compares the float average promoted to
     * double with literal 0.2 and subtracts that double offset only when
     * the average is greater. The stored unit is millivolts. */
    float average = total / 4.0f;
    if ((double)average > 0.2) {
        average = (float)((double)average - 0.2);
    }
    out->millivolts[18] = average;
    GPIO_SetPins(GPIO_PORT_B, LIGHTNING_DRIVE);
}

void ycs_connector_scan_lightning(ycs_lightning_scan_t *out)
{
    if (out == 0) {
        return;
    }
    GPIO_ResetPins(GPIO_PORT_B, LIGHTNING_DRIVE);
    DDL_DelayMS(SCAN_START_MS);
    for (uint8_t channel = 0U; channel < 7U; ++channel) {
        ycs_select_channel(channel);
        DDL_DelayMS(SCAN_CHANNEL_MS);
        out->millivolts[channel] = raw_millivolts(ycs_adc_read(7U));
    }
    GPIO_SetPins(GPIO_PORT_B, LIGHTNING_DRIVE);
}
