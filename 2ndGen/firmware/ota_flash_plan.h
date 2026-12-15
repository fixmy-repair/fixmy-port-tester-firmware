#ifndef GEN2_OTA_FLASH_PLAN_H
#define GEN2_OTA_FLASH_PLAN_H

#include <stdint.h>

#define OTA_STAGE_BASE 0x28000u
#define OTA_STAGE_SECTOR 0x2000u
#define OTA_STAGE_SECTORS 18u
#define OTA_APP_MAX 0x23000u
#define OTA_BOOT_RECORD_ADDRESS 0x7f000u

/* The board-specific driver must erase/program and verify before returning 1.
 * These callbacks are the only bridge to flash hardware in this module. */
typedef int (*OtaEraseFn)(uint32_t sector_address, void *context);
typedef int (*OtaWriteFn)(uint32_t address, const uint8_t *data,
                          uint32_t length, void *context);
typedef struct {
    OtaEraseFn erase;
    OtaWriteFn write;
    void *context;
} OtaFlashOps;

typedef struct {
    uint32_t next_address;
    uint32_t total_bytes;
    uint16_t buffered;
    uint8_t active;
    uint8_t reserved;
    uint8_t bytes[OTA_STAGE_SECTOR];
} OtaStageWriter;

int ota_erase_stage(const OtaFlashOps *ops);
void ota_stage_start(OtaStageWriter *writer);
int ota_stage_append(OtaStageWriter *writer, const uint8_t *data,
                     uint32_t length, const OtaFlashOps *ops);
int ota_stage_finish(OtaStageWriter *writer, uint32_t expected_length,
                     const OtaFlashOps *ops);
int ota_write_boot_record(const uint8_t record[8], const OtaFlashOps *ops);

#endif
