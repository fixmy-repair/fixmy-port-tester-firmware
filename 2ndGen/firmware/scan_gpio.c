/* The stock GPIO helpers write these 16-bit set/reset registers by ORing
 * one bit. This selects a scan channel; it does not configure the pins or
 * establish which HDMI breakout contact is connected to that channel.
 */
#include "scan_gpio.h"
#include "scan_model.h"

#define GPIO_SET_BASE 0x4005380au
#define GPIO_RESET_BASE 0x40053808u
#define GPIO_PWPR 0x40053bfcu
#define GPIO_PCR_BASE 0x40053c00u

static int valid(const ScanGpioBus *bus)
{
    return bus != 0 && bus->read16 != 0 && bus->write16 != 0;
}

static void configure_pin(const ScanGpioBus *bus, unsigned port,
                          unsigned position)
{
    uint32_t pcr = GPIO_PCR_BASE + port * 0x40u + position * 4u;
    bus->write16(GPIO_PWPR, 0xa501u, bus->context);
    uint16_t old_pcr = bus->read16(pcr, bus->context);
    bus->write16(pcr, (old_pcr & (uint16_t)~0xd276u) | 0x62u,
                 bus->context);
    bus->write16(pcr + 2u,
                 bus->read16(pcr + 2u, bus->context) & (uint16_t)~0x100u,
                 bus->context);
    bus->write16(GPIO_PWPR, 0xa500u, bus->context);
}

static void select_bit(const ScanGpioBus *bus, unsigned port, uint16_t pin,
                       unsigned set)
{
    uint32_t address = (set ? GPIO_SET_BASE : GPIO_RESET_BASE) + port * 0x10u;
    bus->write16(address, bus->read16(address, bus->context) | pin,
                 bus->context);
}

int scan_gpio_prepare(const ScanGpioBus *bus)
{
    if (!valid(bus))
        return 0;
    configure_pin(bus, 2u, 13u);
    configure_pin(bus, 2u, 14u);
    configure_pin(bus, 2u, 15u);
    configure_pin(bus, 0u, 8u);
    configure_pin(bus, 1u, 15u);
    configure_pin(bus, 1u, 14u);
    select_bit(bus, 0u, 0x0100u, 0u);
    select_bit(bus, 1u, 0x8000u, 0u);
    select_bit(bus, 1u, 0x4000u, 0u);
    return 1;
}

int scan_gpio_select(const ScanGpioBus *bus, unsigned position)
{
    if (!valid(bus))
        return 0;
    uint8_t bits = scan_selector_bits(position);
    if (bits == 0xffu)
        return 0;
    select_bit(bus, 0u, 0x0100u, bits & 0x01u);
    select_bit(bus, 1u, 0x8000u, bits & 0x02u);
    select_bit(bus, 1u, 0x4000u, bits & 0x04u);
    select_bit(bus, 2u, 0x2000u, bits & 0x08u);
    select_bit(bus, 2u, 0x4000u, bits & 0x10u);
    select_bit(bus, 2u, 0x8000u, bits & 0x20u);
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

ScanGpioBus scan_gpio_direct_bus(void)
{
    ScanGpioBus bus = {direct_read16, direct_write16, 0};
    return bus;
}
