#include "ycs_temperature.h"

#include "hc32_ll_clk.h"
#include "hc32_ll_fcg.h"
#include "hc32_ll_ots.h"

int ycs_temperature_init(void)
{
    stc_ots_init_t config;
    if (OTS_StructInit(&config) != LL_OK) {
        return -1;
    }
    config.u16ClockSrc = OTS_CLK_XTAL;
    config.u16AutoOffEn = OTS_AUTO_OFF_ENABLE; /* Original 0x16AC8 sets bit 3. */
    config.f32SlopeK = 737272.75f; /* Image literal 0x16AF8. */
    config.f32OffsetM = 27.55f;    /* Image literal 0x16AFC. */
    FCG_Fcg3PeriphClockCmd(FCG3_PERIPH_OTS, ENABLE);
    if (OTS_Init(&config) != LL_OK) {
        return -1;
    }
    CLK_LrcCmd(ENABLE);
    return 0;
}

int ycs_temperature_read(float *celsius)
{
    if (celsius == 0) {
        return -1;
    }
    if (OTS_Polling(celsius, 10000U) != LL_OK) {
        *celsius = 0.0f;
        return -1;
    }
    return 0;
}
