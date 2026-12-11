/* Board-specific display bus setup reconstructed from firmware 0x17378.
 * The original configures DMA1 channel 0 and disables it. No other call to
 * DMA_Cmd appears in the supplied application; keep this channel disabled. */

#include "ycs_lcd_bus.h"

#include "hc32_ll_aos.h"
#include "hc32_ll_dma.h"
#include "hc32_ll_fcg.h"
#include "hc32_ll_gpio.h"
#include "hc32_ll_spi.h"

int32_t ycs_lcd_bus_init(void)
{
    stc_gpio_init_t pins;
    stc_spi_init_t spi;
    stc_dma_init_t dma;
    int32_t result;

    (void)GPIO_StructInit(&pins);
    pins.u16PinDrv = PIN_HIGH_DRV;
    (void)GPIO_Init(GPIO_PORT_B, GPIO_PIN_05, &pins);
    (void)GPIO_Init(GPIO_PORT_B, GPIO_PIN_06, &pins);
    (void)GPIO_Init(GPIO_PORT_B, GPIO_PIN_07, &pins);
    GPIO_SetFunc(GPIO_PORT_B, GPIO_PIN_05, 42U);
    GPIO_SetFunc(GPIO_PORT_B, GPIO_PIN_06, 43U);
    GPIO_SetFunc(GPIO_PORT_B, GPIO_PIN_07, 40U);

    FCG_Fcg1PeriphClockCmd(FCG1_PERIPH_SPI3, ENABLE);
    (void)SPI_StructInit(&spi);
    spi.u32WireMode = SPI_4_WIRE;
    spi.u32TransMode = SPI_SEND_ONLY;
    spi.u32MasterSlave = SPI_MASTER;
    spi.u32Parity = SPI_PARITY_INVD;
    spi.u32SpiMode = SPI_MD_0;
    spi.u32BaudRatePrescaler = SPI_BR_CLK_DIV2;
    spi.u32DataBits = SPI_DATA_SIZE_8BIT;
    spi.u32FirstBit = SPI_FIRST_MSB;
    spi.u32FrameLevel = SPI_1_FRAME;
    result = SPI_Init(CM_SPI3, &spi);
    if (result != LL_OK) {
        return result;
    }

    FCG_Fcg0PeriphClockCmd(FCG0_PERIPH_DMA1 | FCG0_PERIPH_AOS, ENABLE);
    (void)DMA_StructInit(&dma);
    dma.u32SrcAddr = 0x1FFF8050UL;
    dma.u32DestAddr = CM_SPI3_BASE;
    dma.u32DataWidth = DMA_DATAWIDTH_8BIT;
    dma.u32BlockSize = 1U;
    dma.u32TransCount = 1U;
    dma.u32SrcAddrInc = DMA_SRC_ADDR_INC;
    dma.u32DestAddrInc = DMA_DEST_ADDR_FIX;
    result = DMA_Init(CM_DMA1, DMA_CH0, &dma);
    if (result != LL_OK) {
        return result;
    }
    AOS_SetTriggerEventSrc(AOS_DMA1_0, EVT_SRC_SPI1_SPTI);
    DMA_Cmd(CM_DMA1, DISABLE);
    SPI_Cmd(CM_SPI3, ENABLE);
    return LL_OK;
}
