/* Append-only menu preference commit, derived from original 0x12928. */
#include "ycs_prefs_store.h"

static const uint8_t active_marker[4] = {0x55U, 0x55U, 0xAAU, 0xAAU};
static const uint8_t erased_marker[4] = {0xFFU, 0xFFU, 0xFFU, 0xFFU};
static const uint8_t retired_marker[4] = {0U, 0U, 0U, 0U};
static const uint8_t obsolete_header[4] = {0xACU, 0xFFU, 0xFFU, 0xFFU};

static const uint8_t *at(const ycs_prefs_store_t *store, uint32_t address)
{
    if (address >= YCS_PREFS_SECTOR_A && address < YCS_PREFS_SECTOR_B) {
        return store->sector_a + address - YCS_PREFS_SECTOR_A;
    }
    if (address >= YCS_PREFS_SECTOR_B &&
        address < YCS_PREFS_SECTOR_B + YCS_PREFS_SECTOR_SIZE) {
        return store->sector_b + address - YCS_PREFS_SECTOR_B;
    }
    return 0;
}

static uint8_t matches(const uint8_t *actual, const uint8_t *expected,
                       uint32_t length)
{
    uint32_t i;
    for (i = 0U; i < length; ++i) {
        if (actual[i] != expected[i]) {
            return 0U;
        }
    }
    return 1U;
}

static uint8_t known_marker(const uint8_t *marker)
{
    return matches(marker, active_marker, 4U) != 0U ||
           matches(marker, erased_marker, 4U) != 0U ||
           matches(marker, retired_marker, 4U) != 0U;
}

static uint16_t record_span(uint8_t length)
{
    return (uint16_t)(4U + (((uint16_t)length + 3U) & ~3U));
}

static uint32_t find_complete_target(const uint8_t *sector, uint32_t base,
                                     uint8_t id, uint8_t value)
{
    uint32_t offset = 4U;
    while (offset + 4U <= YCS_PREFS_SECTOR_SIZE) {
        const uint8_t *record = sector + offset;
        uint16_t span;
        if (matches(record, erased_marker, 4U) != 0U) {
            break;
        }
        span = record_span(record[2]);
        if (offset + span > YCS_PREFS_SECTOR_SIZE) {
            break;
        }
        if (record[0] == 0xFFU && record[1] == id && record[2] == 1U &&
            record[3] == (uint8_t)(0xFFU ^ id ^ 1U ^ value) &&
            record[4] == value) {
            return base + offset;
        }
        offset += span;
    }
    return 0xDFFCU;
}

static uint32_t find_complete_version(const uint8_t *sector, uint32_t base,
                                      const uint8_t version[7])
{
    uint32_t offset = 4U;
    while (offset + 4U <= YCS_PREFS_SECTOR_SIZE - 4U) {
        const uint8_t *record = sector + offset;
        uint16_t span;
        uint8_t checksum = 0xFFU ^ 7U;
        if (matches(record, erased_marker, 4U) != 0U) {
            break;
        }
        span = record_span(record[2]);
        if (offset + span > YCS_PREFS_SECTOR_SIZE - 4U) {
            break;
        }
        for (uint8_t i = 0U; i < 7U; ++i) {
            checksum ^= version[i];
        }
        if (record[0] == 0xFFU && record[1] == 0U && record[2] == 7U &&
            record[3] == checksum &&
            matches(record + 4U, version, 7U) != 0U) {
            return base + offset;
        }
        offset += span;
    }
    return 0xDFFCU;
}

static ycs_prefs_result_t retire_other_records(const ycs_prefs_store_t *store,
                                               uint8_t id, uint32_t keep,
                                               uint8_t *changed)
{
    const uint8_t *sectors[2] = {store->sector_a, store->sector_b};
    const uint32_t bases[2] = {YCS_PREFS_SECTOR_A, YCS_PREFS_SECTOR_B};
    for (uint8_t index = 0U; index < 2U; ++index) {
        uint32_t offset = 4U;
        if (matches(sectors[index], active_marker, 4U) == 0U) {
            continue;
        }
        while (offset + 4U <= YCS_PREFS_SECTOR_SIZE) {
            const uint8_t *record = sectors[index] + offset;
            uint16_t span;
            uint32_t address = bases[index] + offset;
            if (matches(record, erased_marker, 4U) != 0U) {
                break;
            }
            span = record_span(record[2]);
            if (offset + span > YCS_PREFS_SECTOR_SIZE) {
                break;
            }
            if (record[0] == 0xFFU && record[1] == id && address != keep) {
                if (store->program(store->context, address,
                                   obsolete_header, 4U) != 0 ||
                    record[0] != 0xACU) {
                    return YCS_PREFS_IO_ERROR;
                }
                *changed = 1U;
            }
            offset += span;
        }
    }
    return YCS_PREFS_WRITTEN;
}

ycs_prefs_result_t ycs_prefs_commit_byte(const ycs_prefs_store_t *store,
                                          uint8_t id, uint8_t value)
{
    ycs_prefs_byte_plan_t plan;
    const uint8_t *destination;
    const uint8_t *marker;
    uint32_t sector_address;
    uint32_t existing;
    uint8_t changed = 0U;

    if (store == 0 || store->sector_a == 0 || store->sector_b == 0 ||
        store->program == 0 || (id != 1U && (id < 5U || id > 9U))) {
        return YCS_PREFS_INVALID;
    }
    if (known_marker(store->sector_a) == 0U ||
        known_marker(store->sector_b) == 0U) {
        return YCS_PREFS_INVALID;
    }
    if ((matches(store->sector_a, retired_marker, 4U) != 0U &&
         matches(store->sector_b, erased_marker, 4U) != 0U) ||
        (matches(store->sector_b, retired_marker, 4U) != 0U &&
         matches(store->sector_a, erased_marker, 4U) != 0U)) {
        return YCS_PREFS_NEEDS_ROLLOVER;
    }
    /* A completed record can survive a failed retirement of older copies.
     * Reuse it on retry instead of consuming another flash slot. */
    existing = matches(store->sector_a, active_marker, 4U) == 0U ? 0xDFFCU :
        find_complete_target(store->sector_a, YCS_PREFS_SECTOR_A,
                             id, value);
    if (existing == 0xDFFCU &&
        matches(store->sector_b, active_marker, 4U) != 0U) {
        existing = find_complete_target(store->sector_b, YCS_PREFS_SECTOR_B,
                                        id, value);
    }
    if (existing != 0xDFFCU) {
        ycs_prefs_result_t result = retire_other_records(store, id, existing,
                                                          &changed);
        return result == YCS_PREFS_IO_ERROR ? result :
            changed != 0U ? YCS_PREFS_WRITTEN : YCS_PREFS_UNCHANGED;
    }
    if (ycs_prefs_plan_byte(store->sector_a, store->sector_b,
                            id, value, &plan) == 0U) {
        return YCS_PREFS_NEEDS_ROLLOVER;
    }
    destination = at(store, plan.address);
    if (destination == 0 || matches(destination, plan.record, 8U) != 0U) {
        return YCS_PREFS_INVALID;
    }
    if (plan.needs_marker != 0U) {
        sector_address = plan.address < YCS_PREFS_SECTOR_B ?
            YCS_PREFS_SECTOR_A : YCS_PREFS_SECTOR_B;
        marker = at(store, sector_address);
        if (marker == 0 || matches(marker, erased_marker, 4U) == 0U) {
            return YCS_PREFS_INVALID;
        }
        if (store->program(store->context, sector_address,
                           active_marker, 4U) != 0 ||
            matches(marker, active_marker, 4U) == 0U) {
            return YCS_PREFS_IO_ERROR;
        }
    }
    if (store->program(store->context, plan.address, plan.record, 8U) != 0 ||
        matches(destination, plan.record, 8U) == 0U) {
        return YCS_PREFS_IO_ERROR;
    }
    return retire_other_records(store, id, plan.address, &changed);
}

ycs_prefs_result_t ycs_prefs_commit_version(const ycs_prefs_store_t *store,
                                             const uint8_t version[7])
{
    ycs_prefs_version_plan_t plan;
    const uint8_t *destination;
    const uint8_t *marker;
    uint32_t sector_address;
    uint32_t existing;
    uint8_t changed = 0U;

    if (store == 0 || version == 0 || store->sector_a == 0 ||
        store->sector_b == 0 || store->program == 0 ||
        known_marker(store->sector_a) == 0U ||
        known_marker(store->sector_b) == 0U) {
        return YCS_PREFS_INVALID;
    }
    if ((matches(store->sector_a, retired_marker, 4U) != 0U &&
         matches(store->sector_b, erased_marker, 4U) != 0U) ||
        (matches(store->sector_b, retired_marker, 4U) != 0U &&
         matches(store->sector_a, erased_marker, 4U) != 0U)) {
        return YCS_PREFS_NEEDS_ROLLOVER;
    }
    existing = matches(store->sector_a, active_marker, 4U) == 0U ? 0xDFFCU :
        find_complete_version(store->sector_a, YCS_PREFS_SECTOR_A, version);
    if (existing == 0xDFFCU &&
        matches(store->sector_b, active_marker, 4U) != 0U) {
        existing = find_complete_version(store->sector_b, YCS_PREFS_SECTOR_B,
                                         version);
    }
    if (existing != 0xDFFCU) {
        ycs_prefs_result_t result = retire_other_records(store, 0U, existing,
                                                          &changed);
        return result == YCS_PREFS_IO_ERROR ? result :
            changed != 0U ? YCS_PREFS_WRITTEN : YCS_PREFS_UNCHANGED;
    }
    if (ycs_prefs_plan_version(store->sector_a, store->sector_b,
                               version, &plan) == 0U) {
        return YCS_PREFS_NEEDS_ROLLOVER;
    }
    destination = at(store, plan.address);
    if (destination == 0 || matches(destination, erased_marker, 4U) == 0U ||
        matches(destination + 4U, erased_marker, 4U) == 0U ||
        matches(destination + 8U, erased_marker, 4U) == 0U) {
        return YCS_PREFS_INVALID;
    }
    if (plan.needs_marker != 0U) {
        sector_address = plan.address < YCS_PREFS_SECTOR_B ?
            YCS_PREFS_SECTOR_A : YCS_PREFS_SECTOR_B;
        marker = at(store, sector_address);
        if (marker == 0 || matches(marker, erased_marker, 4U) == 0U) {
            return YCS_PREFS_INVALID;
        }
        if (store->program(store->context, sector_address,
                           active_marker, 4U) != 0 ||
            matches(marker, active_marker, 4U) == 0U) {
            return YCS_PREFS_IO_ERROR;
        }
    }
    if (store->program(store->context, plan.address, plan.record, 12U) != 0 ||
        matches(destination, plan.record, 12U) == 0U) {
        return YCS_PREFS_IO_ERROR;
    }
    return retire_other_records(store, 0U, plan.address, &changed);
}

static ycs_prefs_result_t perform_rollover(const ycs_prefs_store_t *store,
                                            const ycs_prefs_rollover_plan_t *plan,
                                            const uint8_t *record,
                                            uint8_t record_size)
{
    const uint8_t *source;
    const uint8_t *destination;
    uint16_t next = 4U;
    uint16_t index;

    source = at(store, plan->source_base);
    destination = at(store, plan->destination_base);
    if (source == 0 || destination == 0 ||
        store->erase(store->context, plan->destination_base) != 0) {
        return YCS_PREFS_IO_ERROR;
    }
    for (uint16_t i = 0U; i < YCS_PREFS_SECTOR_SIZE; ++i) {
        if (destination[i] != 0xFFU) {
            return YCS_PREFS_IO_ERROR;
        }
    }
    for (index = 0U; index < 256U; ++index) {
        uint16_t offset = plan->offsets[index];
        if (offset != 0xFFFFU) {
            const uint8_t *record_source = source + offset;
            uint16_t span = record_span(record_source[2]);
            for (uint16_t word_offset = 0U; word_offset < span;
                 word_offset += 4U) {
                const uint8_t *part = record_source + word_offset;
                const uint8_t *written = destination + next + word_offset;
                if (store->program(store->context,
                                   plan->destination_base + next + word_offset,
                                   part, 4U) != 0 ||
                    matches(written, part, 4U) == 0U) {
                    return YCS_PREFS_IO_ERROR;
                }
            }
            next = (uint16_t)(next + span);
        }
    }
    if (next != plan->next_offset) {
        return YCS_PREFS_INVALID;
    }
    if (store->program(store->context,
                       plan->destination_base + next, record,
                       record_size) != 0 ||
        matches(destination + next, record, record_size) == 0U) {
        return YCS_PREFS_IO_ERROR;
    }
    if (matches(source, active_marker, 4U) != 0U &&
        (store->program(store->context, plan->source_base,
                        retired_marker, 4U) != 0 ||
         matches(source, retired_marker, 4U) == 0U)) {
        return YCS_PREFS_IO_ERROR;
    }
    if (store->program(store->context, plan->destination_base,
                       active_marker, 4U) != 0 ||
        matches(destination, active_marker, 4U) == 0U) {
        return YCS_PREFS_IO_ERROR;
    }
    return YCS_PREFS_WRITTEN;
}

ycs_prefs_result_t ycs_prefs_rollover_byte(const ycs_prefs_store_t *store,
                                            uint8_t id, uint8_t value)
{
    ycs_prefs_rollover_plan_t plan;
    uint8_t record[8];
    if (store == 0 || store->sector_a == 0 || store->sector_b == 0 ||
        store->program == 0 || store->erase == 0 ||
        ycs_prefs_plan_rollover(store->sector_a, store->sector_b,
                                id, &plan) == 0U) {
        return YCS_PREFS_INVALID;
    }
    ycs_prefs_encode_byte(id, value, record);
    return perform_rollover(store, &plan, record, 8U);
}

ycs_prefs_result_t ycs_prefs_rollover_version(const ycs_prefs_store_t *store,
                                               const uint8_t version[7])
{
    ycs_prefs_rollover_plan_t plan;
    uint8_t record[12];
    if (store == 0 || version == 0 || store->sector_a == 0 ||
        store->sector_b == 0 || store->program == 0 || store->erase == 0 ||
        ycs_prefs_plan_rollover_version(store->sector_a, store->sector_b,
                                        &plan) == 0U) {
        return YCS_PREFS_INVALID;
    }
    ycs_prefs_encode_version(version, record);
    return perform_rollover(store, &plan, record, 12U);
}
