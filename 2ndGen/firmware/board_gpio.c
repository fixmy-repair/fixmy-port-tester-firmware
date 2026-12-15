/* GPIO order observed from stock 0xF6B4 -> 0xF7E4/0xFB20/0xF7D0 and
 * 0xFC6C. This module does not infer the analog role of these nets. */
#include "board_gpio.h"

#define GPIO_INPUT_A 0x40053800u
#define GPIO_SET_B 0x4005381au
#define GPIO_RESET_B 0x40053818u
#define GPIO_PWPR 0x40053bfcu
#define GPIO_PCR_BASE 0x40053c00u

static int valid(const ScanGpioBus *bus)
{
    return bus != 0 && bus->read16 != 0 && bus->write16 != 0;
}

static void configure(const ScanGpioBus *bus, unsigned port,
                      unsigned pin, uint16_t mode)
{
    void *context = bus->context;
    const uint32_t pcr = GPIO_PCR_BASE + 0x40u * port + 4u * pin;
    /* Stock GPIO configuration updates these fields one at a time before
     * changing the output latch. Keep the intermediate register writes. */
    static const uint16_t fields[] = {
        0x4000u, 0x1000u, 0x0200u, 0x0040u,
        0x0004u, 0x0030u, 0x8000u, 0x0002u,
    };
    bus->write16(GPIO_PWPR, 0xa501u, context);
    for (unsigned index = 0u; index < sizeof(fields) / sizeof(fields[0]);
         ++index) {
        const uint16_t previous = bus->read16(pcr, context);
        bus->write16(pcr,
                     (uint16_t)((previous & (uint16_t)~fields[index]) |
                                (mode & fields[index])), context);
    }
    bus->write16(pcr + 2u,
                 bus->read16(pcr + 2u, context) & (uint16_t)~0x100u,
                 context);
    bus->write16(GPIO_PWPR, 0xa500u, context);
}

static void set_b(const ScanGpioBus *bus, uint16_t pin)
{
    bus->write16(GPIO_SET_B,
                 bus->read16(GPIO_SET_B, bus->context) | pin,
                 bus->context);
}

static void reset_b(const ScanGpioBus *bus, uint16_t pin)
{
    bus->write16(GPIO_RESET_B,
                 bus->read16(GPIO_RESET_B, bus->context) | pin,
                 bus->context);
}

int gen2_board_gpio_early(const ScanGpioBus *bus)
{
    if (!valid(bus))
        return 0;
    configure(bus, 0u, 0u, 0x44u);
    configure(bus, 1u, 1u, 0x66u);
    set_b(bus, 0x0002u);
    configure(bus, 1u, 10u, 0x44u);
    reset_b(bus, 0x0002u);
    set_b(bus, 0x0004u);
    return 1;
}

int gen2_board_gpio_task_start(const ScanGpioBus *bus)
{
    if (!valid(bus))
        return 0;
    configure(bus, 1u, 2u, 0x66u);
    set_b(bus, 0x0004u);
    return 1;
}

int gen2_board_power_release(const ScanGpioBus *bus)
{
    if (!valid(bus))
        return 0;
    set_b(bus, 0x0002u);
    reset_b(bus, 0x0004u);
    return 1;
}

int gen2_board_gpio_lcd(const ScanGpioBus *bus)
{
    if (!valid(bus))
        return 0;
    configure(bus, 1u, 9u, 0x46u);
    configure(bus, 5u, 2u, 0x46u);
    configure(bus, 1u, 8u, 0x46u);
    configure(bus, 1u, 5u, 0x26u);
    return 1;
}

int gen2_board_gpio_buzzer(const ScanGpioBus *bus)
{
    if (!valid(bus))
        return 0;
    configure(bus, 1u, 4u, 0x66u);
    set_b(bus, 0x0010u);
    return 1;
}

int gen2_board_button_high(const ScanGpioBus *bus)
{
    if (!valid(bus))
        return -1;
    return (bus->read16(GPIO_INPUT_A, bus->context) & 1u) != 0u;
}
