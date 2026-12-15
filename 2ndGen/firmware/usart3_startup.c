/* Register layout from stock USBFIX_V0.4.6 and HC32F460 device header.
 * Clock tree configuration and the actual IRQ1 vector are caller-owned.
 */
#include "usart3_startup.h"

#define USART3 0x40021000u
#define PWC_FCG1 0x40048004u
#define GPIO_PWPR 0x40053bfcu
#define GPIO_PFSRB12 0x40053c72u
#define GPIO_PFSRB13 0x40053c76u
#define INTC_SEL1 0x40051060u
#define NVIC_IPR0 0xe000e400u
#define NVIC_ICPR0 0xe000e280u
#define NVIC_ISER0 0xe000e100u
#define BAUD 1000000u

typedef struct {
    uint8_t offset;
    uint8_t width;
    uint32_t value;
} Gen2UsartWrite;

/* The stock USART initialization library writes individual fields even when
 * a register has just been cleared. Preserve those ordered MMIO accesses:
 * the peripheral can react to intermediate states that a final-value model
 * cannot represent. This trace is from task 0 at 0x10158. */
static const Gen2UsartWrite stock_setup[] = {
    {0x0cu, 4u, 0x801b0000u},
    {0x10u, 4u, 0u}, {0x14u, 4u, 0u},
    {0x08u, 4u, 0xffffu},
    {0x18u, 4u, 0u}, {0x18u, 4u, 0u}, {0x18u, 4u, 0u},
    {0x10u, 4u, 0u}, {0x10u, 2u, 0u},
    {0x10u, 4u, 0u}, {0x10u, 4u, 0u},
    {0x11u, 2u, 0u}, {0x13u, 1u, 0u},
    {0x14u, 1u, 0u}, {0x14u, 4u, 0u},
    {0x14u, 2u, 0u}, {0x14u, 4u, 0u},
    {0x15u, 2u, 0u}, {0x14u, 4u, 0u}, {0x17u, 1u, 0u},
    {0x0cu, 4u, 0x801b0000u}, {0x0cu, 4u, 0x801b0000u},
    {0x0cu, 4u, 0x801b0000u}, {0x0cu, 4u, 0x801b0000u},
    {0x0cu, 4u, 0x801b0000u}, {0x0cu, 4u, 0x801b0000u},
    {0x0cu, 4u, 0x801b0000u}, {0x0cu, 4u, 0x801b0000u},
    {0x0du, 1u, 0x80u},
    {0x0cu, 4u, 0x801b8000u}, {0x0cu, 4u, 0x801b8000u},
    {0x0du, 1u, 0x80u},
    {0x0cu, 4u, 0x801b8000u}, {0x0du, 1u, 0x80u},
    {0x0cu, 4u, 0x801b8000u},
    {0x0cu, 4u, 0x801a8000u}, {0x0cu, 4u, 0x80188000u},
    {0x0eu, 1u, 0u},
    {0x0cu, 4u, 0x80008000u}, {0x0cu, 4u, 0x80008000u},
    {0x0eu, 1u, 0u},
    {0x0cu, 4u, 0x80008000u}, {0x0fu, 1u, 0x80u},
    {0x0cu, 4u, 0x80008000u}, {0x0cu, 4u, 0x80008000u},
    {0x0cu, 4u, 0x80008000u}, {0x0cu, 4u, 0x80008000u},
};

static void write_setup(const Gen2Usart3StartupBus *bus,
                        const Gen2UsartWrite *entry)
{
    const uint32_t address = USART3 + entry->offset;
    if (entry->width == 4u)
        bus->write32(address, entry->value, bus->context);
    else if (entry->width == 2u)
        bus->write16(address, (uint16_t)entry->value, bus->context);
    else
        bus->write8(address, (uint8_t)entry->value, bus->context);
}

static int divider(uint32_t pclk1_hz, uint32_t *brr, uint32_t *fraction_enable)
{
    if (pclk1_hz < 8u * BAUD || pclk1_hz > 256u * 8u * BAUD)
        return 0;
    uint32_t whole = pclk1_hz / (8u * BAUD);
    uint32_t integer = whole - 1u;
    uint32_t remainder = pclk1_hz % (8u * BAUD);
    if (remainder == 0u) {
        /* Stock initializes BRR to 0xffff, retaining bit 7 and the
         * disabled fractional field when it writes the integer byte. */
        *brr = (integer << 8) | 0xffu;
        *fraction_enable = 0u;
        return 1;
    }
    uint64_t numerator = (uint64_t)256u * 8u * (integer + 1u) * BAUD;
    uint32_t ratio = (uint32_t)(numerator / pclk1_hz);
    if (ratio < 128u || ratio > 255u)
        return 0;
    uint32_t fraction = ratio - 128u;
    uint64_t actual = (uint64_t)pclk1_hz * ratio;
    uint64_t target = (uint64_t)8u * (integer + 1u) * 256u * BAUD;
    uint64_t error = actual > target ? actual - target : target - actual;
    if (error > target / 50u) /* Reject more than 2% baud error. */
        return 0;
    /* Bit 7 is retained from stock's initial 0xffff BRR write; only
     * bits 0-6 hold the computed fractional divisor. */
    *brr = (integer << 8) | 0x80u | fraction;
    *fraction_enable = 1u;
    return 1;
}

static void configure_uart_pin(const Gen2Usart3StartupBus *bus,
                               uint32_t pfs, uint16_t function)
{
    void *context = bus->context;
    bus->write16(GPIO_PWPR, 0xa501u, context);
    const uint16_t selected =
        (bus->read16(pfs, context) & (uint16_t)~0x3fu) | function;
    bus->write16(pfs, selected, context);
    /* The stock pin helper then clears PFS bit 8 before relocking GPIO. */
    bus->write16(pfs, selected & (uint16_t)~0x100u, context);
    bus->write16(GPIO_PWPR, 0xa500u, context);
}

int gen2_usart3_prepare(const Gen2Usart3StartupBus *bus, uint32_t pclk1_hz)
{
    uint32_t brr, fractional;
    if (bus == 0 || bus->read16 == 0 || bus->write16 == 0 ||
        bus->read32 == 0 || bus->write32 == 0 || bus->write8 == 0 ||
        !divider(pclk1_hz, &brr, &fractional))
        return 0;
    void *context = bus->context;
    bus->write32(PWC_FCG1, bus->read32(PWC_FCG1, context) & ~0x04000000u,
                 context);
    configure_uart_pin(bus, GPIO_PFSRB12, 0x20u);
    configure_uart_pin(bus, GPIO_PFSRB13, 0x21u);
    for (unsigned index = 0u;
         index < sizeof(stock_setup) / sizeof(stock_setup[0]); ++index)
        write_setup(bus, &stock_setup[index]);
    bus->write32(USART3 + 0x0cu, 0x80008000u | (fractional << 29), context);
    bus->write32(USART3 + 0x08u, 0xff00u | (brr & 0xffu), context);
    bus->write32(USART3 + 0x08u, brr, context);
    bus->write32(INTC_SEL1, 289u, context); /* USART3 receive source. */
    bus->write8(NVIC_IPR0 + 1u, 0x20u, context); /* IRQ1 priority. */
    return 1;
}

void gen2_usart3_enable_rx_irq(const Gen2Usart3StartupBus *bus)
{
    if (bus == 0 || bus->read32 == 0 || bus->write32 == 0)
        return;
    void *context = bus->context;
    bus->write32(NVIC_ICPR0, 1u << 1, context);
    bus->write32(NVIC_ISER0, 1u << 1, context);
    const uint32_t control = bus->read32(USART3 + 0x0cu, context);
    bus->write32(USART3 + 0x0cu, control | 0x08u, context);
    bus->write32(USART3 + 0x0cu, control | 0x0cu, context);
    bus->write32(USART3 + 0x0cu, control | 0x2cu, context);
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

Gen2Usart3StartupBus gen2_usart3_direct_startup_bus(void)
{
    Gen2Usart3StartupBus bus = {direct_read16, direct_write16,
                               direct_read32, direct_write32,
                               direct_write8, 0};
    return bus;
}
