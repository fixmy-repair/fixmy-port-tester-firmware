/* Stock clock routine 0xC700, reduced to the required MMIO sequence.
 * In contrast to stock's eventual continuation after a ready timeout, this
 * version does not select an unlocked PLL. */
#include "clock_tree.h"

#define PWC_FCG0 0x40048000u
#define PWC_WP 0x40048010u
#define CMU 0x40054000u
#define CMU_SCFGR (CMU + 0x20u)
#define CMU_CKSWR (CMU + 0x26u)
#define CMU_XTALCR (CMU + 0x32u)
#define CMU_PLLCR (CMU + 0x2au)
#define CMU_STATUS (CMU + 0x3cu)
#define CMU_PLLCFGR (CMU + 0x100u)
#define CMU_CFG410 (CMU + 0x410u)
#define CMU_WP (CMU + 0x3feu)
#define EFM_FAPRT 0x40010400u
#define EFM_FWMC 0x40010408u

static int valid(const Gen2ClockBus *bus)
{
    return bus != 0 && bus->read8 != 0 && bus->write8 != 0 &&
           bus->read16 != 0 && bus->write16 != 0 &&
           bus->read32 != 0 && bus->write32 != 0;
}

static void cmu_unlock(const Gen2ClockBus *bus)
{
    bus->write16(CMU_WP, 0xa501u, bus->context);
}

static void cmu_lock(const Gen2ClockBus *bus)
{
    bus->write16(CMU_WP, 0xa500u, bus->context);
}

static int wait_ready(const Gen2ClockBus *bus, uint8_t mask,
                      uint32_t poll_limit)
{
    for (uint32_t index = 0u; index < poll_limit; ++index)
        if ((bus->read8(CMU_STATUS, bus->context) & mask) != 0u)
            return 1;
    return 0;
}

int gen2_clock_prepare(const Gen2ClockBus *bus, uint32_t poll_limit)
{
    if (!valid(bus) || poll_limit == 0u)
        return 0;
    void *context = bus->context;
    uint32_t saved_fcg[4];
    for (unsigned index = 0u; index < 4u; ++index)
        saved_fcg[index] = bus->read32(PWC_FCG0 + 4u * index, context);

    /* Stock bus-divider bytes 0,1,0,1,2,2,1 => SCFGR 0x00112210. */
    bus->write32(PWC_WP, 0xa5a50001u, context);
    cmu_unlock(bus);
    bus->write32(CMU_SCFGR, 0x00112210u, context);
    cmu_lock(bus);
    /* Stock writes all four saved gate words before closing PWC write
     * access, even when those writes leave their final values unchanged. */
    for (unsigned index = 0u; index < 4u; ++index)
        bus->write32(PWC_FCG0 + 4u * index, saved_fcg[index], context);
    bus->write32(PWC_WP, 0xa5a50000u, context);

    cmu_unlock(bus);
    const uint8_t cfg = bus->read8(CMU_CFG410, context);
    const uint8_t cfg_enable = (uint8_t)((cfg & 0x0fu) | 0x80u);
    bus->write8(CMU_CFG410, cfg_enable, context);
    bus->write8(CMU_CFG410, cfg_enable, context);
    bus->write8(CMU_CFG410, (uint8_t)(cfg_enable | 0x20u), context);
    cmu_lock(bus);

    cmu_unlock(bus);
    bus->write8(CMU_XTALCR,
                bus->read8(CMU_XTALCR, context) & (uint8_t)~1u,
                context);
    cmu_lock(bus);
    /* Stock oscillator start polls status source 1 (bit 3) for at most
     * 0x1000 reads, then continues even if it did not report ready. */
    (void)wait_ready(bus, 0x08u, 0x1000u);

    cmu_unlock(bus);
    bus->write32(CMU_PLLCFGR, bus->read32(CMU_PLLCFGR, context), context);
    cmu_lock(bus);

    /* Preserve the five stock writes in factor order. On this MCU the
     * sequence may matter even though a combined write has the same final
     * register value in an ordinary memory model. */
    static const struct {
        uint32_t mask;
        uint32_t value;
    } pll_factors[] = {
        {0xf0000000u, 0x10000000u},
        {0x0f000000u, 0x01000000u},
        {0x00f00000u, 0x00100000u},
        {0x0001ff00u, 0x00002900u},
        {0x0000009fu, 0x00000000u},
    };
    cmu_unlock(bus);
    for (unsigned index = 0u;
         index < sizeof(pll_factors) / sizeof(pll_factors[0]); ++index) {
        const uint32_t previous = bus->read32(CMU_PLLCFGR, context);
        bus->write32(CMU_PLLCFGR,
                     (previous & ~pll_factors[index].mask) |
                     pll_factors[index].value, context);
    }
    cmu_lock(bus);

    bus->write32(EFM_FAPRT, 0x123u, context);
    bus->write32(EFM_FAPRT, 0x3210u, context);
    bus->write32(EFM_FWMC,
                 (bus->read32(EFM_FWMC, context) & ~0xf0u) | 0x40u,
                 context);

    cmu_unlock(bus);
    bus->write8(CMU_PLLCR,
                bus->read8(CMU_PLLCR, context) & (uint8_t)~1u,
                context);
    cmu_lock(bus);
    /* Stock source 2 is the PLL-ready flag at bit 5. Bit 6 is source 3. */
    if (!wait_ready(bus, 0x20u, poll_limit))
        return 0;

    /* Match stock's temporary peripheral gating while switching to PLL. */
    bus->write32(PWC_WP, 0xa5a50001u, context);
    bus->write32(PWC_FCG0, 0xfffffaeeu, context);
    for (unsigned index = 1u; index < 4u; ++index)
        bus->write32(PWC_FCG0 + 4u * index, 0xffffffffu, context);
    cmu_unlock(bus);
    bus->write8(CMU_CKSWR,
                (bus->read8(CMU_CKSWR, context) & (uint8_t)~7u) | 5u,
                context);
    cmu_lock(bus);
    for (unsigned index = 0u; index < 4u; ++index)
        bus->write32(PWC_FCG0 + 4u * index, saved_fcg[index], context);
    bus->write32(PWC_WP, 0xa5a50000u, context);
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

Gen2ClockBus gen2_clock_direct_bus(void)
{
    Gen2ClockBus bus = {direct_read8, direct_write8,
                        direct_read16, direct_write16,
                        direct_read32, direct_write32, 0};
    return bus;
}
