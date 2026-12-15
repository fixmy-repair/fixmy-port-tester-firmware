/* ADC1 register offsets and initialization reconstructed from stock
 * USBFIX_V0.4.6. Analog stimulus and physical pin mapping remain unknown.
 */
#include "scan_adc.h"
#include "scan_model.h"

#define ADC1 0x40040000u
#define PWC_FCG3 0x4004800cu
#define ADC_STR (ADC1 + 0x00u)
#define ADC_CR0 (ADC1 + 0x02u)
#define ADC_CR1 (ADC1 + 0x04u)
#define ADC_CHSELRA (ADC1 + 0x0cu)
#define ADC_SSTR0 (ADC1 + 0x20u)
#define ADC_ISR (ADC1 + 0x46u)
#define ADC_ICR (ADC1 + 0x47u)
#define ADC_DR0 (ADC1 + 0x50u)

static int valid(const ScanAdcBus *bus)
{
    return bus != 0 && bus->read8 != 0 && bus->write8 != 0 &&
           bus->read16 != 0 && bus->write16 != 0 &&
           bus->read32 != 0 && bus->write32 != 0;
}

int scan_adc_prepare(const ScanAdcBus *bus)
{
    if (!valid(bus))
        return 0;
    void *context = bus->context;
    bus->write32(PWC_FCG3, bus->read32(PWC_FCG3, context) & ~1u, context);
    bus->write8(ADC_STR, 0u, context);
    bus->write16(ADC_CR0, bus->read16(ADC_CR0, context) &
                 (uint16_t)~0xf3u, context);
    bus->write16(ADC_CR1, bus->read16(ADC_CR1, context) &
                 (uint16_t)~4u, context);
    bus->write8(ADC_ICR, 0u, context);
    for (unsigned channel = 2u; channel <= 7u; ++channel)
        bus->write8(ADC_SSTR0 + channel, 2u, context);
    bus->write32(ADC_CHSELRA,
                 bus->read32(ADC_CHSELRA, context) | 0xfcu, context);
    return 1;
}

int scan_adc_sample(const ScanAdcBus *bus, uint32_t poll_limit, float volts[6])
{
    if (!valid(bus) || volts == 0 || poll_limit == 0u)
        return 0;
    void *context = bus->context;
    if ((bus->read32(ADC_CHSELRA, context) & 0xfcu) != 0xfcu)
        return 0;
    bus->write8(ADC_STR, 1u, context);
    uint32_t count = 0u;
    while (count < poll_limit &&
           (bus->read8(ADC_ISR, context) & 1u) == 0u)
        ++count;
    if (count == poll_limit)
        return 0;
    uint16_t raw[6];
    for (unsigned index = 0u; index < 6u; ++index)
        raw[index] = bus->read16(ADC_DR0 + 2u * (index + 2u), context);
    bus->write8(ADC_ISR, bus->read8(ADC_ISR, context) & (uint8_t)~1u,
                context);
    for (unsigned index = 0u; index < 6u; ++index)
        volts[index] = scan_adc_volts(raw[index]);
    return 1;
}

static uint8_t direct_read8(uint32_t address, void *context)
{
    (void)context;
    return *(volatile uint8_t *)(uintptr_t)address;
}

static void direct_write8(uint32_t address, uint8_t value, void *context)
{
    (void)context;
    *(volatile uint8_t *)(uintptr_t)address = value;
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

ScanAdcBus scan_adc_direct_bus(void)
{
    ScanAdcBus bus = {direct_read8, direct_write8, direct_read16,
                      direct_write16, direct_read32, direct_write32, 0};
    return bus;
}
