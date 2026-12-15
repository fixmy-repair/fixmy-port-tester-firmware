/* Reconstructed from stock USBFIX_V0.4.6 timer init at 0x10044 and IRQ
 * handler at 0x10130. These MMIO writes are offline-verified, not tested on
 * the second-generation board. */
#include "timer4_tick.h"

#define PWC_FCG1 0x40048008u
#define TIMER4 0x40017000u
#define TIMER4_CMP (TIMER4 + 0x42u)
#define TIMER4_INT (TIMER4 + 0x46u)
#define TIMER4_CTL (TIMER4 + 0x48u)
#define TIMER4_CFG (TIMER4 + 0x4au)
#define INTC_SEL0 0x4005105cu
#define NVIC_IPR0 0xe000e400u
#define NVIC_ICPR0 0xe000e280u
#define NVIC_ISER0 0xe000e100u

static int valid(const Timer4Bus *bus)
{
    return bus != 0 && bus->read16 != 0 && bus->write8 != 0 &&
           bus->write16 != 0 && bus->read32 != 0 && bus->write32 != 0;
}

int timer4_tick_prepare(const Timer4Bus *bus)
{
    if (!valid(bus))
        return 0;
    void *context = bus->context;
    bus->write32(PWC_FCG1, bus->read32(PWC_FCG1, context) & ~0x100u,
                 context);
    bus->write16(TIMER4_CTL, 0x50u, context);
    bus->write16(TIMER4_INT, 0u, context);
    bus->write16(TIMER4_CMP, 0xffffu, context);
    bus->write16(TIMER4_CFG, 0u, context);
    bus->write16(TIMER4_CTL, 0x143u, context);
    bus->write16(TIMER4_CMP, 0x2904u, context);
    bus->write32(INTC_SEL0,
                 (bus->read32(INTC_SEL0, context) & ~0x1ffu) | 0x146u,
                 context);
    bus->write8(NVIC_IPR0, 0xf0u, context);
    bus->write32(NVIC_ICPR0, 1u, context);
    bus->write32(NVIC_ISER0, 1u, context);
    bus->write16(TIMER4_CTL, 0x153u, context);
    bus->write16(TIMER4_CTL, 0x113u, context);
    return 1;
}

int timer4_tick_service(const Timer4Bus *bus, volatile uint32_t *tick)
{
    if (!valid(bus) || tick == 0)
        return 0;
    bus->write16(TIMER4_CTL,
                 bus->read16(TIMER4_CTL, bus->context) & (uint16_t)~0x200u,
                 bus->context);
    *tick = *tick + 1u;
    return 1;
}

int timer4_tick_service_keys(const Timer4Bus *timer_bus,
                             volatile uint32_t *tick,
                             const ScanGpioBus *gpio_bus, Gen2Key keys[3])
{
    if (!valid(timer_bus) || tick == 0 || keys == 0 || gpio_bus == 0 ||
        gpio_bus->read16 == 0 || gpio_bus->write16 == 0)
        return 0;
    timer_bus->write16(TIMER4_CTL,
                       timer_bus->read16(TIMER4_CTL, timer_bus->context) &
                           (uint16_t)~0x200u,
                       timer_bus->context);
    gen2_keys_tick(keys, gen2_keys_pressed(gpio_bus));
    *tick = *tick + 1u;
    return 1;
}

static uint16_t direct_read16(uint32_t address, void *context)
{
    (void)context;
    return *(volatile uint16_t *)(uintptr_t)address;
}

static void direct_write8(uint32_t address, uint8_t value, void *context)
{
    (void)context;
    *(volatile uint8_t *)(uintptr_t)address = value;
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

Timer4Bus timer4_direct_bus(void)
{
    Timer4Bus bus = {direct_read16, direct_write8, direct_write16,
                     direct_read32, direct_write32, 0};
    return bus;
}
