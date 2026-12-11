/* Read side of the original preference log at 0xA000 and 0xC000.
 * Reconstructed from FUN_131BA and FUN_128C0. Writes are gated separately. */
#include "ycs_prefs.h"
#include "ycs_version.h"

#ifndef YCS_ALLOW_PREF_FLASH_WRITES
#define YCS_ALLOW_PREF_FLASH_WRITES 0
#endif

static uint8_t flash_byte(uint32_t address)
{
    return *(const volatile uint8_t *)(uintptr_t)address;
}

static uint8_t read_sector(uint32_t start, uint32_t end,
                           uint8_t id, uint8_t expected_length,
                           uint8_t *value)
{
    uint32_t address = start + 4U;
    while (address + 4U <= end) {
        uint8_t status = flash_byte(address);
        uint8_t record_id = flash_byte(address + 1U);
        uint8_t length = flash_byte(address + 2U);
        uint32_t padded = ((uint32_t)length + 3U) & ~3U;
        if (status == 0xFFU && record_id == id &&
            length == expected_length &&
            address + 4U + padded <= end) {
            for (uint8_t i = 0U; i < expected_length; ++i) {
                value[i] = flash_byte(address + 4U + i);
            }
            return 1U;
        }
        if (address + 4U + padded > end) {
            break;
        }
        address += 4U + padded;
    }
    return 0U;
}

static uint8_t read_record(uint8_t id, uint8_t length, uint8_t *value)
{
    if (value == 0 || length == 0U) {
        return 0U;
    }
#if YCS_ALLOW_PREF_FLASH_WRITES
    /* The original A-first reader ignores markers. After a compacting
     * rollover the new active sector must win, including across reboot. A
     * retired source remains readable during an interrupted marker change. */
    uint32_t marker_a = *(const volatile uint32_t *)(uintptr_t)0xA000U;
    uint32_t marker_b = *(const volatile uint32_t *)(uintptr_t)0xC000U;
    if (marker_a == 0xAAAA5555UL && marker_b != 0xAAAA5555UL) {
        if (read_sector(0xA000U, 0xC000U, id, length, value) != 0U) {
            return 1U;
        }
        return marker_b == 0U ? read_sector(0xC000U, 0xDFFCU,
                                            id, length, value) : 0U;
    }
    if (marker_b == 0xAAAA5555UL && marker_a != 0xAAAA5555UL) {
        if (read_sector(0xC000U, 0xDFFCU, id, length, value) != 0U) {
            return 1U;
        }
        return marker_a == 0U ? read_sector(0xA000U, 0xC000U,
                                            id, length, value) : 0U;
    }
    if (marker_a == 0U && marker_b != 0xAAAA5555UL) {
        return read_sector(0xA000U, 0xC000U, id, length, value);
    }
    if (marker_b == 0U && marker_a != 0xAAAA5555UL) {
        return read_sector(0xC000U, 0xDFFCU, id, length, value);
    }
#endif
    if (read_sector(0xA000U, 0xC000U, id, length, value) != 0U) {
        return 1U;
    }
    return read_sector(0xC000U, 0xDFFCU, id, length, value);
}

uint8_t ycs_prefs_read_byte(uint8_t id, uint8_t *value)
{
    return id >= 5U && id <= 9U ? read_record(id, 1U, value) : 0U;
}

uint8_t ycs_prefs_read_version(char version[8])
{
    if (version == 0 ||
        read_record(0U, 7U, (uint8_t *)version) == 0U) {
        return 0U;
    }
    version[7] = '\0';
    return 1U;
}

uint8_t ycs_prefs_version_needs_update(void)
{
    char version[8];
    if (ycs_prefs_read_version(version) == 0U) {
        return 1U;
    }
    for (uint8_t i = 0U; i < 7U; ++i) {
        if (version[i] != YCS_VERSION_TEXT[i]) {
            return 1U;
        }
    }
    return 0U;
}
