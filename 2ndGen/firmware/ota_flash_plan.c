/* Stock staging uses 8 KiB erase/program blocks. This source emits only
 * bounded write requests; it does not address EFM registers directly.
 */
#include "ota_flash_plan.h"

int ota_erase_stage(const OtaFlashOps *ops)
{
    if (ops == 0 || ops->erase == 0)
        return 0;
    for (uint32_t sector = 0; sector < OTA_STAGE_SECTORS; ++sector) {
        if (!ops->erase(OTA_STAGE_BASE + sector * OTA_STAGE_SECTOR,
                        ops->context))
            return 0;
    }
    return 1;
}

void ota_stage_start(OtaStageWriter *writer)
{
    if (writer == 0)
        return;
    writer->next_address = OTA_STAGE_BASE;
    writer->total_bytes = 0u;
    writer->buffered = 0u;
    writer->active = 1u;
    for (unsigned i = 0; i < OTA_STAGE_SECTOR; ++i)
        writer->bytes[i] = 0xffu;
}

int ota_stage_append(OtaStageWriter *writer, const uint8_t *data,
                     uint32_t length, const OtaFlashOps *ops)
{
    if (writer == 0 || data == 0 || ops == 0 || ops->write == 0 ||
        !writer->active ||
        length > OTA_APP_MAX - writer->total_bytes)
        return 0;
    for (uint32_t i = 0; i < length; ++i) {
        writer->bytes[writer->buffered++] = data[i];
        ++writer->total_bytes;
        if (writer->buffered == OTA_STAGE_SECTOR) {
            if (!ops->write(writer->next_address, writer->bytes,
                            OTA_STAGE_SECTOR, ops->context)) {
                writer->active = 0u;
                return 0;
            }
            writer->next_address += OTA_STAGE_SECTOR;
            writer->buffered = 0u;
            for (unsigned j = 0; j < OTA_STAGE_SECTOR; ++j)
                writer->bytes[j] = 0xffu;
        }
    }
    return 1;
}

int ota_stage_finish(OtaStageWriter *writer, uint32_t expected_length,
                     const OtaFlashOps *ops)
{
    if (writer == 0 || ops == 0 || ops->write == 0 || !writer->active ||
        writer->total_bytes != expected_length ||
        expected_length > OTA_APP_MAX)
        return 0;
    if (writer->buffered != 0u) {
        const uint32_t aligned = ((uint32_t)writer->buffered + 3u) & ~3u;
        if (!ops->write(writer->next_address, writer->bytes, aligned,
                        ops->context)) {
            writer->active = 0u;
            return 0;
        }
    }
    writer->active = 0u;
    return 1;
}

int ota_write_boot_record(const uint8_t record[8], const OtaFlashOps *ops)
{
    if (record == 0 || ops == 0 || ops->write == 0 ||
        record[0] != 0x5au || record[7] != 0u)
        return 0;
    return ops->write(OTA_BOOT_RECORD_ADDRESS, record, 8u, ops->context);
}
