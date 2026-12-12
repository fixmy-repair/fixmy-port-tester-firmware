/* Hardware adapter for the separately testable preference log writer. */
#include "ycs_prefs.h"
#include "ycs_prefs_store.h"
#include "hc32_ll_efm.h"
#include "core_cm4.h"

#ifndef YCS_ALLOW_PREF_FLASH_WRITES
#define YCS_ALLOW_PREF_FLASH_WRITES 0
#endif

static int program_flash(void *context, uint32_t address,
                         const uint8_t *bytes, uint32_t length)
{
    uint32_t words[3];
    uint32_t i;
    (void)context;
    if (bytes == 0 || (length != 4U && length != 8U && length != 12U)) {
        return -1;
    }
    for (i = 0U; i < length / 4U; ++i) {
        const uint8_t *src = bytes + i * 4U;
        words[i] = (uint32_t)src[0] | ((uint32_t)src[1] << 8) |
                   ((uint32_t)src[2] << 16) | ((uint32_t)src[3] << 24);
    }
    return EFM_Program(address, (uint8_t *)words, length) == LL_OK ?
        0 : -1;
}

static int erase_flash(void *context, uint32_t address)
{
    (void)context;
    if (address != YCS_PREFS_SECTOR_A &&
        address != YCS_PREFS_SECTOR_B) {
        return -1;
    }
    return EFM_SectorErase(address) == LL_OK ? 0 : -1;
}

static uint8_t write_byte(uint8_t id, uint8_t value)
{
    ycs_prefs_store_t store;
    ycs_prefs_result_t result;
    store.sector_a = (const uint8_t *)(uintptr_t)YCS_PREFS_SECTOR_A;
    store.sector_b = (const uint8_t *)(uintptr_t)YCS_PREFS_SECTOR_B;
    store.program = program_flash;
    store.context = 0;
    store.erase = erase_flash;
    for (uint32_t attempts = 0U; attempts < 100000U; ++attempts) {
        if (EFM_GetStatus(EFM_FLAG_RDY) == SET) {
            break;
        }
        if (attempts == 99999U) {
            return 0U;
        }
    }
    EFM_REG_Unlock();
    EFM_FWMC_Cmd(ENABLE);
    result = ycs_prefs_commit_byte(&store, id, value);
    if (result == YCS_PREFS_NEEDS_ROLLOVER) {
        result = ycs_prefs_rollover_byte(&store, id, value);
    }
    EFM_FWMC_Cmd(DISABLE);
    EFM_REG_Lock();
    return result == YCS_PREFS_WRITTEN || result == YCS_PREFS_UNCHANGED;
}

uint8_t ycs_prefs_write_boot_flag(void)
{
    uint32_t interrupt_state = __get_PRIMASK();
    uint8_t result;
    __disable_irq();
    result = write_byte(1U, 0x11U);
    __set_PRIMASK(interrupt_state);
    return result;
}

#if YCS_ALLOW_PREF_FLASH_WRITES
uint8_t ycs_prefs_write_byte(uint8_t id, uint8_t value)
{
    return write_byte(id, value);
}

uint8_t ycs_prefs_write_version(const uint8_t version[7])
{
    ycs_prefs_store_t store;
    ycs_prefs_result_t result;
    if (version == 0) {
        return 0U;
    }
    store.sector_a = (const uint8_t *)(uintptr_t)YCS_PREFS_SECTOR_A;
    store.sector_b = (const uint8_t *)(uintptr_t)YCS_PREFS_SECTOR_B;
    store.program = program_flash;
    store.context = 0;
    store.erase = erase_flash;
    for (uint32_t attempts = 0U; attempts < 100000U; ++attempts) {
        if (EFM_GetStatus(EFM_FLAG_RDY) == SET) {
            break;
        }
        if (attempts == 99999U) {
            return 0U;
        }
    }
    EFM_REG_Unlock();
    EFM_FWMC_Cmd(ENABLE);
    result = ycs_prefs_commit_version(&store, version);
    if (result == YCS_PREFS_NEEDS_ROLLOVER) {
        result = ycs_prefs_rollover_version(&store, version);
    }
    EFM_FWMC_Cmd(DISABLE);
    EFM_REG_Lock();
    return result == YCS_PREFS_WRITTEN || result == YCS_PREFS_UNCHANGED;
}
#else
uint8_t ycs_prefs_write_byte(uint8_t id, uint8_t value)
{
    (void)id;
    (void)value;
    return 0U;
}

uint8_t ycs_prefs_write_version(const uint8_t version[7])
{
    (void)version;
    return 0U;
}
#endif
