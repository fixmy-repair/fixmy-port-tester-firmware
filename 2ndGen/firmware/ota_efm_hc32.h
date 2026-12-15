#ifndef GEN2_OTA_EFM_HC32_H
#define GEN2_OTA_EFM_HC32_H

#include "ota_flash_plan.h"

/* Bus indirection makes the same register sequence testable without hardware. */
typedef uint32_t (*OtaEfmRead32)(uint32_t address, void *context);
typedef void (*OtaEfmWrite32)(uint32_t address, uint32_t value, void *context);
typedef uint32_t (*OtaEfmEnterCritical)(void *context);
typedef void (*OtaEfmLeaveCritical)(uint32_t saved, void *context);
typedef struct {
    OtaEfmRead32 read32;
    OtaEfmWrite32 write32;
    void *context;
    uint32_t poll_limit;
    OtaEfmEnterCritical enter_critical;
    OtaEfmLeaveCritical leave_critical;
} OtaEfmBus;

int ota_hc32_erase(uint32_t sector_address, void *context);
int ota_hc32_write(uint32_t address, const uint8_t *data,
                   uint32_t length, void *context);
OtaFlashOps ota_hc32_flash_ops(OtaEfmBus *bus);

/* Direct volatile bus, for a future HC32F46x application integration. */
OtaEfmBus ota_hc32_direct_bus(void);

#endif
