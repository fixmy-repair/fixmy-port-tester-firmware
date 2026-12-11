/* USB board wiring and PLL configuration recovered from 0x1D2C0,
 * 0x1D96E, and 0x1D9C4 of the supplied image. Offline reconstruction. */
#include "usb_bsp.h"
#include "usb_dev_int.h"
#include "hc32_ll_clk.h"
#include "hc32_ll_fcg.h"
#include "hc32_ll_gpio.h"
#include "hc32_ll_interrupts.h"

usb_core_instance usb_dev;

static void ycs_usb_irq(void)
{
    usb_isr_handler(&usb_dev);
}

void usb_bsp_init(usb_core_instance *pdev, stc_usb_port_identify *port)
{
    stc_clock_pllx_init_t pll;
    stc_gpio_init_t gpio;
    (void)pdev;
    (void)port;

    LL_PERIPH_WE(LL_PERIPH_EFM | LL_PERIPH_FCG | LL_PERIPH_GPIO |
                 LL_PERIPH_PWC_CLK_RMU | LL_PERIPH_SRAM);
    (void)CLK_PLLxStructInit(&pll);
    pll.u8PLLState = CLK_PLLX_ON;
    pll.PLLCFGR = 0x66605301UL;
    (void)CLK_PLLxInit(&pll);
    CLK_SetUSBClockSrc(CLK_USBCLK_PLLXP);

    (void)GPIO_StructInit(&gpio);
    gpio.u16PinAttr = PIN_ATTR_ANALOG;
    (void)GPIO_Init(GPIO_PORT_A, GPIO_PIN_11, &gpio);
    (void)GPIO_Init(GPIO_PORT_A, GPIO_PIN_12, &gpio);
    GPIO_SetFunc(GPIO_PORT_A, GPIO_PIN_09, GPIO_FUNC_10);
    FCG_Fcg1PeriphClockCmd(FCG1_PERIPH_USBFS, ENABLE);
}

void usb_bsp_nvicconfig(usb_core_instance *pdev)
{
    stc_irq_signin_config_t irq;
    (void)pdev;
    irq.enIRQn = INT030_IRQn;
    irq.enIntSrc = INT_SRC_USBFS_GLB;
    irq.pfnCallback = ycs_usb_irq;
    (void)INTC_IrqSignIn(&irq);
    NVIC_ClearPendingIRQ(INT030_IRQn);
    NVIC_SetPriority(INT030_IRQn, DDL_IRQ_PRIO_15);
    NVIC_EnableIRQ(INT030_IRQn);
}

void usb_udelay(uint32_t usec)
{
    volatile uint32_t i;
    uint32_t cycles = ((SystemCoreClock + 999999UL) / 1000000UL) * usec;
    for (i = 0; i < cycles; ++i) { }
}

void usb_mdelay(uint32_t msec)
{
    while (msec-- != 0) {
        usb_udelay(1000);
    }
}
