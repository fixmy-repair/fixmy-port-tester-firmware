/* The original routine at 0x10490 matches the HDSC DDL 3.2.0
 * ev_hc32f460_lqfp100_v2 BSP_CLK_Init configuration.
 * Based on Xiaohua Semiconductor Co., Ltd. source, BSD 3-Clause;
 * see firmware/vendor/HDSC/LICENSE. */
#include "ycs_clock.h"
#include "hc32_ll.h"
#include "hc32_ll_clk.h"
#include "hc32_ll_efm.h"
#include "hc32_ll_gpio.h"
#include "hc32_ll_pwc.h"
#include "hc32_ll_sram.h"

void ycs_clock_init(void)
{
    stc_clock_xtal_init_t xtal;
    stc_clock_pll_init_t pll;

    LL_PERIPH_WE(LL_PERIPH_ALL);
    GPIO_AnalogCmd(GPIO_PORT_H, GPIO_PIN_00 | GPIO_PIN_01, ENABLE);
    (void)CLK_XtalStructInit(&xtal);
    (void)CLK_PLLStructInit(&pll);
    CLK_SetClockDiv(CLK_BUS_CLK_ALL,
                    CLK_HCLK_DIV1 | CLK_EXCLK_DIV2 | CLK_PCLK0_DIV1 |
                    CLK_PCLK1_DIV2 | CLK_PCLK2_DIV4 | CLK_PCLK3_DIV4 |
                    CLK_PCLK4_DIV2);

    xtal.u8Mode = CLK_XTAL_MD_OSC;
    xtal.u8Drv = CLK_XTAL_DRV_ULOW;
    xtal.u8State = CLK_XTAL_ON;
    xtal.u8StableTime = CLK_XTAL_STB_2MS;
    (void)CLK_XtalInit(&xtal);

    pll.PLLCFGR = 0;
    pll.PLLCFGR_f.PLLM = 0;
    pll.PLLCFGR_f.PLLN = 49;
    pll.PLLCFGR_f.PLLP = 1;
    pll.PLLCFGR_f.PLLQ = 1;
    pll.PLLCFGR_f.PLLR = 1;
    pll.PLLCFGR_f.PLLSRC = CLK_PLL_SRC_XTAL;
    pll.u8PLLState = CLK_PLL_ON;
    (void)CLK_PLLInit(&pll);
    while (SET != CLK_GetStableStatus(CLK_STB_FLAG_PLL)) { }

    SRAM_SetWaitCycle(SRAM_SRAMH, SRAM_WAIT_CYCLE0, SRAM_WAIT_CYCLE0);
    SRAM_SetWaitCycle(SRAM_SRAM12 | SRAM_SRAM3 | SRAM_SRAMR,
                      SRAM_WAIT_CYCLE1, SRAM_WAIT_CYCLE1);
    (void)EFM_SetWaitCycle(EFM_WAIT_CYCLE5);
    GPIO_SetReadWaitCycle(GPIO_RD_WAIT3);
    (void)PWC_HighSpeedToHighPerformance();
    CLK_SetSysClockSrc(CLK_SYSCLK_SRC_PLL);
}
