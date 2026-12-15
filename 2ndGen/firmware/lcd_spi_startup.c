/* Stock USBFIX_V0.4.6 0xBB1C register writes, reproduced in order.
 * Each operation is (previous register value & keep) | set. The PFSR
 * halfword writes are kept separate from the 32-bit peripheral writes.
 * This is an offline reconstruction and has not yet been run on hardware.
 */
#include "lcd_spi_startup.h"

typedef struct {
    uint32_t address;
    uint32_t keep;
    uint32_t set;
    uint8_t width;
} SpiSetupOp;

static const SpiSetupOp setup[] = {
    {0x40048004u, 0xfffbffffu, 0x00000000u, 4u}, /* 00 */
    {0x40053bfcu, 0x00000000u, 0x0000a501u, 2u}, /* 01 */
    {0x40053c5au, 0x0000ffc0u, 0x0000002bu, 2u}, /* 02 */
    {0x40053c5au, 0x0000fec0u, 0x0000002bu, 2u}, /* 03 */
    {0x40053bfcu, 0x00000000u, 0x0000a500u, 2u}, /* 04 */
    {0x40053bfcu, 0x00000000u, 0x0000a501u, 2u}, /* 05 */
    {0x40053c5eu, 0x0000ffc0u, 0x00000028u, 2u}, /* 06 */
    {0x40053c5eu, 0x0000fec0u, 0x00000028u, 2u}, /* 07 */
    {0x40053bfcu, 0x00000000u, 0x0000a500u, 2u}, /* 08 */
    {0x40020018u, 0xffff7fffu, 0x00008000u, 4u}, /* 09 */
    {0x40020018u, 0xffff3fffu, 0x0000c000u, 4u}, /* 10 */
    {0x40020018u, 0xffff1fffu, 0x0000e000u, 4u}, /* 11 */
    {0x4002000cu, 0xff8fffffu, 0x00000000u, 4u}, /* 12 */
    {0x4002000cu, 0xf88fffffu, 0x00000000u, 4u}, /* 13 */
    {0x4002000cu, 0x888fffffu, 0x50000000u, 4u}, /* 14 */
    {0x40020018u, 0xffff1f1fu, 0x0000e000u, 4u}, /* 15 */
    {0x4002000cu, 0x888ffeffu, 0x50000000u, 4u}, /* 16 */
    {0x4002000cu, 0x888ffcffu, 0x50000000u, 4u}, /* 17 */
    {0x4002000cu, 0x888ff8ffu, 0x50000000u, 4u}, /* 18 */
    {0x4002000cu, 0x888ff0ffu, 0x50000000u, 4u}, /* 19 */
    {0x4002000cu, 0x888ff0bfu, 0x50000000u, 4u}, /* 20 */
    {0x4002000cu, 0x888ff0bcu, 0x50000000u, 4u}, /* 21 */
    {0x40020018u, 0xffff0f1fu, 0x0000e000u, 4u}, /* 22 */
    {0x40020018u, 0xffff001fu, 0x0000e400u, 4u}, /* 23 */
    {0x40020018u, 0xffff0003u, 0x0000e408u, 4u}, /* 24 */
    {0x40020018u, 0xffff0001u, 0x0000e40au, 4u}, /* 25 */
    {0x40020018u, 0xffff0000u, 0x0000e40bu, 4u}, /* 26 */
    {0x40020004u, 0xfffffffeu, 0x00000001u, 4u}, /* 27 */
    {0x40020004u, 0xfffffffcu, 0x00000003u, 4u}, /* 28 */
    {0x40020004u, 0xfffffff4u, 0x0000000bu, 4u}, /* 29 */
    {0x40020004u, 0xffffff74u, 0x0000000bu, 4u}, /* 30 */
    {0x40020004u, 0xffffef74u, 0x0000000bu, 4u}, /* 31 */
    {0x40020004u, 0xffffcf74u, 0x0000000bu, 4u}, /* 32 */
    {0x40020004u, 0xffff4f74u, 0x0000000bu, 4u}, /* 33 */
    {0x40020004u, 0xffff0f74u, 0x0000000bu, 4u}, /* 34 */
    {0x40020004u, 0xffff0f34u, 0x0000004bu, 4u}, /* 35 */
    {0x40048010u, 0x00000000u, 0xa5a50001u, 4u}, /* 36 */
    {0x40048000u, 0x00000000u, 0x00000000u, 4u}, /* 37 */
    {0x40048010u, 0x00000000u, 0xa5a50000u, 4u}, /* 38 */
    {0x40048010u, 0x00000000u, 0xa5a50001u, 4u}, /* 39 */
    {0x40048000u, 0x00000000u, 0x00000000u, 4u}, /* 40 */
    {0x40048010u, 0x00000000u, 0xa5a50000u, 4u}, /* 41 */
    {0x40053000u, 0xfffffffeu, 0x00000001u, 4u}, /* 42 */
    {0x4005309cu, 0xffffefffu, 0x00000000u, 4u}, /* 43 */
    {0x40053080u, 0x00000000u, 0x00000000u, 4u}, /* 44 */
    {0x40053084u, 0x00000000u, 0x40020000u, 4u}, /* 45 */
    {0x40053088u, 0xfffffc00u, 0x00000001u, 4u}, /* 46 */
    {0x40053088u, 0x0000fc00u, 0x00000001u, 4u}, /* 47 */
    {0x4005308cu, 0xfffffc00u, 0x00000000u, 4u}, /* 48 */
    {0x4005308cu, 0xfc00fc00u, 0x00000000u, 4u}, /* 49 */
    {0x40053090u, 0xfff00000u, 0x00000000u, 4u}, /* 50 */
    {0x40053090u, 0x00000000u, 0x00000000u, 4u}, /* 51 */
    {0x40053094u, 0xfff00000u, 0x00000000u, 4u}, /* 52 */
    {0x40053094u, 0x00000000u, 0x00000000u, 4u}, /* 53 */
    {0x40053098u, 0x00000000u, 0x00000000u, 4u}, /* 54 */
    {0x4005309cu, 0xffffeffcu, 0x00000001u, 4u}, /* 55 */
    {0x4005309cu, 0xffffeff0u, 0x00000001u, 4u}, /* 56 */
    {0x4005309cu, 0xffffefe0u, 0x00000001u, 4u}, /* 57 */
    {0x4005309cu, 0xffffefc0u, 0x00000001u, 4u}, /* 58 */
    {0x4005309cu, 0xffffef80u, 0x00000001u, 4u}, /* 59 */
    {0x4005309cu, 0xffffef00u, 0x00000001u, 4u}, /* 60 */
    {0x4005309cu, 0xffffec00u, 0x00000001u, 4u}, /* 61 */
    {0x4005309cu, 0xffffe800u, 0x00000001u, 4u}, /* 62 */
    {0x4005309cu, 0xffffe000u, 0x00000001u, 4u}, /* 63 */
    {0x4005309cu, 0xffffe000u, 0x00000001u, 4u}, /* 64 */
    {0x40010818u, 0x00000000u, 0x00000136u, 4u}, /* 65 */
    {0x40053000u, 0xfffffffeu, 0x00000001u, 4u}, /* 66 */
};

int gen2_lcd_spi_prepare(const Gen2LcdSpiStartupBus *bus)
{
    if (bus == 0 || bus->read16 == 0 || bus->write16 == 0 ||
        bus->read32 == 0 || bus->write32 == 0)
        return 0;
    void *context = bus->context;
    for (uint32_t index = 0u; index < sizeof(setup) / sizeof(setup[0]);
         ++index) {
        const SpiSetupOp *op = &setup[index];
        if (op->width == 2u) {
            const uint16_t previous = op->keep == 0u ? 0u :
                bus->read16(op->address, context);
            const uint16_t next = (uint16_t)((previous & op->keep) | op->set);
            bus->write16(op->address, next, context);
        } else {
            const uint32_t previous = op->keep == 0u ? 0u :
                bus->read32(op->address, context);
            bus->write32(op->address, (previous & op->keep) | op->set,
                         context);
        }
    }
    return 1;
}

static uint16_t direct_read16(uint32_t address, void *context)
{
    (void)context;
    return *(volatile uint16_t *)(uintptr_t)address;
}

static void direct_write16(uint32_t address, uint16_t value, void *context)
{
    (void)context;
    *(volatile uint16_t *)(uintptr_t)address = value;
}

static uint32_t direct_read32(uint32_t address, void *context)
{
    (void)context;
    return *(volatile uint32_t *)(uintptr_t)address;
}

static void direct_write32(uint32_t address, uint32_t value, void *context)
{
    (void)context;
    *(volatile uint32_t *)(uintptr_t)address = value;
}

Gen2LcdSpiStartupBus gen2_lcd_spi_direct_startup_bus(void)
{
    Gen2LcdSpiStartupBus bus = {direct_read16, direct_write16,
                                direct_read32, direct_write32, 0};
    return bus;
}
