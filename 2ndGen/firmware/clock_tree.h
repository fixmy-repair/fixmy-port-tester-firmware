#ifndef GEN2_CLOCK_TREE_H
#define GEN2_CLOCK_TREE_H

#include <stdint.h>

typedef uint8_t (*Gen2ClockRead8)(uint32_t address, void *context);
typedef void (*Gen2ClockWrite8)(uint32_t address, uint8_t value,
                                void *context);
typedef uint16_t (*Gen2ClockRead16)(uint32_t address, void *context);
typedef void (*Gen2ClockWrite16)(uint32_t address, uint16_t value,
                                 void *context);
typedef uint32_t (*Gen2ClockRead32)(uint32_t address, void *context);
typedef void (*Gen2ClockWrite32)(uint32_t address, uint32_t value,
                                 void *context);

typedef struct {
    Gen2ClockRead8 read8;
    Gen2ClockWrite8 write8;
    Gen2ClockRead16 read16;
    Gen2ClockWrite16 write16;
    Gen2ClockRead32 read32;
    Gen2ClockWrite32 write32;
    void *context;
} Gen2ClockBus;

/* Stock HC32F46x clock setup reconstructed from FUN_0000c700. XTAL status is
 * polled for up to 0x1000 reads, as stock does, without blocking the PLL
 * setup on a timeout. Returns zero if PLL status bit 5 does not report ready
 * before poll_limit reads.
 * On success, core clock is 168 MHz and PCLK1 is 84 MHz by stock formula.
 * This has only been compared with an offline register model. */
int gen2_clock_prepare(const Gen2ClockBus *bus, uint32_t poll_limit);
Gen2ClockBus gen2_clock_direct_bus(void);

#endif
