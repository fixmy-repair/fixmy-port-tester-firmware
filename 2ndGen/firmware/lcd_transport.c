/* Stock SPI byte routine 0xC248, command 0xA290, data 0xA284, and stream
 * 0x9914. Bounded readiness is intentionally stricter than stock's loop. */
#include "lcd_transport.h"

#define SPI3 0x40020000u
#define SPI3_SR (SPI3 + 0x14u)
#define SPI_TX_READY 0x20u
#define GPIO_SET_B 0x4005381au
#define GPIO_RESET_B 0x40053818u
#define GPIO_PORT_STRIDE 0x10u

static int valid(const Gen2LcdTransport *bus)
{
    return bus != 0 && bus->read32 != 0 && bus->write32 != 0 &&
           bus->pin_set != 0 && bus->pin_reset != 0 && bus->settle != 0;
}

int gen2_lcd_spi_byte(const Gen2LcdTransport *bus, uint8_t value,
                      uint32_t poll_limit)
{
    if (!valid(bus) || poll_limit == 0u)
        return 0;
    for (uint32_t attempt = 0u; attempt < poll_limit; ++attempt) {
        if ((bus->read32(SPI3_SR, bus->context) & SPI_TX_READY) != 0u) {
            bus->write32(SPI3, value, bus->context);
            return 1;
        }
    }
    return 0;
}

static int send_controlled(const Gen2LcdTransport *bus, uint8_t value,
                           uint32_t poll_limit, int command)
{
    if (!valid(bus))
        return 0;
    if (command)
        bus->pin_set(1u, 0x100u, bus->context);
    bus->pin_set(1u, 0x020u, bus->context);
    const int sent = gen2_lcd_spi_byte(bus, value, poll_limit);
    if (sent)
        bus->settle(bus->context);
    bus->pin_reset(1u, 0x020u, bus->context);
    if (command)
        bus->pin_reset(1u, 0x100u, bus->context);
    return sent;
}

int gen2_lcd_command(const Gen2LcdTransport *bus, uint8_t value,
                     uint32_t poll_limit)
{
    return send_controlled(bus, value, poll_limit, 1);
}

int gen2_lcd_data(const Gen2LcdTransport *bus, uint8_t value,
                  uint32_t poll_limit)
{
    return send_controlled(bus, value, poll_limit, 0);
}

int gen2_lcd_stream(const Gen2LcdTransport *bus, const uint8_t *bytes,
                    uint32_t length, uint32_t poll_limit)
{
    if (!valid(bus) || (bytes == 0 && length != 0u))
        return 0;
    for (uint32_t index = 0u; index < length; ++index) {
        if (!gen2_lcd_spi_byte(bus, bytes[index], poll_limit))
            return 0;
    }
    return 1;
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

static void direct_pin_set(uint8_t port, uint16_t mask, void *context)
{
    (void)context;
    if (port == 1u || port == 5u) {
        volatile uint16_t *const reg =
            (volatile uint16_t *)(uintptr_t)
                (GPIO_SET_B + (uint32_t)(port - 1u) * GPIO_PORT_STRIDE);
        *reg = (uint16_t)(*reg | mask);
    }
}

static void direct_pin_reset(uint8_t port, uint16_t mask, void *context)
{
    (void)context;
    if (port == 1u || port == 5u) {
        volatile uint16_t *const reg =
            (volatile uint16_t *)(uintptr_t)
                (GPIO_RESET_B + (uint32_t)(port - 1u) * GPIO_PORT_STRIDE);
        *reg = (uint16_t)(*reg | mask);
    }
}

static void direct_settle(void *context)
{
    (void)context;
    for (volatile unsigned count = 0u; count < 2u; ++count) {
        __asm__ volatile("nop");
    }
}

Gen2LcdTransport gen2_lcd_direct_transport(void)
{
    const Gen2LcdTransport bus = {direct_read32, direct_write32,
                                  direct_pin_set, direct_pin_reset,
                                  direct_settle, 0};
    return bus;
}
