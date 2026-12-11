/* Pure record planner for the 0x12928 preference writer. No EFM calls. */
#include "ycs_prefs_log.h"

#define ACTIVE_MARKER 0xAAAA5555UL
#define OBSOLETE_MARKER 0UL
#define NO_ADDRESS 0xDFFCU
#define ERASED_MARKER 0xFFFFFFFFUL

static uint32_t word(const uint8_t *data)
{
    return (uint32_t)data[0] | ((uint32_t)data[1] << 8) |
           ((uint32_t)data[2] << 16) | ((uint32_t)data[3] << 24);
}

static uint8_t known_marker(uint32_t marker)
{
    return marker == ACTIVE_MARKER || marker == OBSOLETE_MARKER ||
           marker == ERASED_MARKER;
}

static uint16_t padded_length(uint8_t length)
{
    return (uint16_t)(((uint16_t)length + 3U) & ~3U);
}

static uint32_t find_active(const uint8_t *sector, uint32_t base, uint8_t id)
{
    uint32_t offset = 4U;
    /* 0x131BA walks headers without checking the sector marker or XOR. */
    while (offset + 4U <= YCS_PREFS_SECTOR_SIZE - 4U) {
        const uint8_t *header = sector + offset;
        if (header[0] == 0xFFU && header[1] == id) {
            return base + offset;
        }
        offset += 4U + padded_length(header[2]);
    }
    return NO_ADDRESS;
}

static uint32_t append_offset(const uint8_t *sector, uint16_t record_size)
{
    uint32_t offset = 4U;
    /* 0x12728 checks for a wholly erased header and reserves at least one
     * trailing word after the padded record. */
    while (offset + record_size < YCS_PREFS_SECTOR_SIZE - 3U) {
        const uint8_t *header = sector + offset;
        if (word(header) == 0xFFFFFFFFUL) {
            return offset;
        }
        offset += 4U + padded_length(header[2]);
    }
    return NO_ADDRESS;
}

void ycs_prefs_encode_byte(uint8_t id, uint8_t value, uint8_t record[8])
{
    record[0] = 0xFFU;
    record[1] = id;
    record[2] = 1U;
    record[4] = value;
    record[3] = (uint8_t)(0xFFU ^ id ^ 1U ^ value);
    record[5] = 0xFFU;
    record[6] = 0xFFU;
    record[7] = 0xFFU;
}

void ycs_prefs_encode_version(const uint8_t version[7], uint8_t record[12])
{
    uint8_t checksum = 0xFFU ^ 7U;
    record[0] = 0xFFU;
    record[1] = 0U;
    record[2] = 7U;
    for (uint8_t i = 0U; i < 7U; ++i) {
        record[4U + i] = version[i];
        checksum ^= version[i];
    }
    record[3] = checksum;
    record[11] = 0xFFU;
}

static uint8_t plan_encoded(const uint8_t *sector_a,
                            const uint8_t *sector_b,
                            uint8_t id, const uint8_t *record,
                            uint8_t length, uint16_t record_size,
                            uint32_t *address, uint32_t *previous_address,
                            uint8_t *needs_marker, uint8_t *unchanged)
{
    uint32_t old_address;
    uint32_t offset;
    uint32_t marker_a;
    uint32_t marker_b;
    const uint8_t *sector;
    const uint8_t *previous;
    uint32_t base;

    marker_a = word(sector_a);
    marker_b = word(sector_b);
    /* A partial or unknown marker may mean an interrupted sector change.
     * Stop before appending or retiring any record in that state. */
    if (known_marker(marker_a) == 0U || known_marker(marker_b) == 0U) {
        return 0U;
    }
    /* The old reader still sees records in a retired sector, but the writer
     * must not preserve one there: that sector may be erased next. */
    old_address = marker_a != ACTIVE_MARKER ? NO_ADDRESS :
        find_active(sector_a, YCS_PREFS_SECTOR_A, id);
    if (old_address == NO_ADDRESS && marker_b == ACTIVE_MARKER) {
        old_address = find_active(sector_b, YCS_PREFS_SECTOR_B, id);
    }
    *previous_address = old_address;
    *unchanged = 0U;
    if (marker_a == OBSOLETE_MARKER && marker_b == OBSOLETE_MARKER) {
        return 0U;
    }
    /* 0x13246 skips a sector whose marker is zero. An erased sector or an
     * active sector can receive the next record. */
    sector = marker_a == OBSOLETE_MARKER ? sector_b : sector_a;
    base = marker_a == OBSOLETE_MARKER ? YCS_PREFS_SECTOR_B :
                                         YCS_PREFS_SECTOR_A;
    offset = append_offset(sector, record_size);
    if (offset == NO_ADDRESS && base == YCS_PREFS_SECTOR_A &&
        marker_b == ACTIVE_MARKER) {
        sector = sector_b;
        base = YCS_PREFS_SECTOR_B;
        offset = append_offset(sector, record_size);
    }
    if (offset == NO_ADDRESS) {
        return 0U;
    }
    if (old_address != NO_ADDRESS) {
        uint32_t old_offset = old_address < YCS_PREFS_SECTOR_B ?
            old_address - YCS_PREFS_SECTOR_A :
            old_address - YCS_PREFS_SECTOR_B;
        previous = old_address < YCS_PREFS_SECTOR_B ?
            sector_a + old_offset : sector_b + old_offset;
        if (old_offset + 4U + padded_length(previous[2]) >
            YCS_PREFS_SECTOR_SIZE - 4U) {
            return 0U;
        }
        /* The original compares only the XOR byte. A power loss after the
         * header word can leave that byte correct while the payload is still
         * erased, so require the stored value before skipping a retry. */
        if (previous[2] == length && previous[3] == record[3]) {
            uint8_t equal = 1U;
            for (uint8_t i = 0U; i < length; ++i) {
                if (previous[4U + i] != record[4U + i]) {
                    equal = 0U;
                }
            }
            if (equal != 0U) {
                *unchanged = 1U;
                *address = old_address;
                *needs_marker = 0U;
                return 1U;
            }
        }
    }
    *address = base + offset;
    *needs_marker = offset == 4U && word(sector) != ACTIVE_MARKER;
    return 1U;
}

uint8_t ycs_prefs_plan_byte(const uint8_t *sector_a,
                            const uint8_t *sector_b,
                            uint8_t id, uint8_t value,
                            ycs_prefs_byte_plan_t *plan)
{
    if (sector_a == 0 || sector_b == 0 || plan == 0) {
        return 0U;
    }
    ycs_prefs_encode_byte(id, value, plan->record);
    return plan_encoded(sector_a, sector_b, id, plan->record, 1U, 8U,
                        &plan->address, &plan->previous_address,
                        &plan->needs_marker, &plan->unchanged);
}

uint8_t ycs_prefs_plan_version(const uint8_t *sector_a,
                               const uint8_t *sector_b,
                               const uint8_t version[7],
                               ycs_prefs_version_plan_t *plan)
{
    if (sector_a == 0 || sector_b == 0 || version == 0 || plan == 0) {
        return 0U;
    }
    ycs_prefs_encode_version(version, plan->record);
    return plan_encoded(sector_a, sector_b, 0U, plan->record, 7U, 12U,
                        &plan->address, &plan->previous_address,
                        &plan->needs_marker, &plan->unchanged);
}

static uint8_t plan_rollover_record(const uint8_t *sector_a,
                                const uint8_t *sector_b,
                                uint8_t changed_id, uint8_t record_size,
                                ycs_prefs_rollover_plan_t *plan)
{
    const uint8_t *source;
    const uint8_t *destination;
    uint32_t marker_a;
    uint32_t marker_b;
    uint32_t offset;
    uint16_t next = 4U;
    uint16_t count = 0U;
    uint16_t id;

    if (sector_a == 0 || sector_b == 0 || plan == 0) {
        return 0U;
    }
    marker_a = word(sector_a);
    marker_b = word(sector_b);
    /* A retired source and erased destination are a recoverable interruption
     * between retiring the old marker and activating the copied log. */
    if ((marker_a == ACTIVE_MARKER &&
         (marker_b == ERASED_MARKER || marker_b == OBSOLETE_MARKER)) ||
        (marker_a == OBSOLETE_MARKER && marker_b == ERASED_MARKER)) {
        source = sector_a;
        destination = sector_b;
        plan->source_base = YCS_PREFS_SECTOR_A;
        plan->destination_base = YCS_PREFS_SECTOR_B;
    } else if ((marker_b == ACTIVE_MARKER &&
                (marker_a == ERASED_MARKER || marker_a == OBSOLETE_MARKER)) ||
               (marker_b == OBSOLETE_MARKER && marker_a == ERASED_MARKER)) {
        source = sector_b;
        destination = sector_a;
        plan->source_base = YCS_PREFS_SECTOR_B;
        plan->destination_base = YCS_PREFS_SECTOR_A;
    } else {
        return 0U;
    }
    for (id = 0U; id < 256U; ++id) {
        plan->offsets[id] = 0xFFFFU;
    }
    if (word(source + YCS_PREFS_SECTOR_SIZE - 4U) != ERASED_MARKER) {
        return 0U;
    }
    offset = 4U;
    while (offset + 4U <= YCS_PREFS_SECTOR_SIZE - 4U) {
        const uint8_t *record = source + offset;
        uint32_t span;
        uint8_t checksum;
        uint16_t i;
        if (word(record) == ERASED_MARKER) {
            for (uint32_t tail = offset; tail < YCS_PREFS_SECTOR_SIZE;
                 ++tail) {
                if (source[tail] != 0xFFU) {
                    return 0U;
                }
            }
            break;
        }
        if ((record[0] != 0xFFU && record[0] != 0xACU) ||
            record[2] == 0U) {
            return 0U;
        }
        span = 4U + (((uint32_t)record[2] + 3U) & ~3U);
        if (offset + span > YCS_PREFS_SECTOR_SIZE - 4U) {
            return 0U;
        }
        if (record[0] == 0xFFU) {
            checksum = 0U;
            for (i = 0U; i < (uint16_t)(4U + record[2]); ++i) {
                if (i != 3U) {
                    checksum ^= record[i];
                }
            }
            if (checksum != record[3]) {
                return 0U;
            }
            if (record[1] != changed_id &&
                plan->offsets[record[1]] == 0xFFFFU) {
                plan->offsets[record[1]] = (uint16_t)offset;
            }
        }
        offset += span;
    }
    /* A legacy retired sector may still be the only copy of an ID because
     * the original reader ignored sector markers. Never erase such a value. */
    if (word(destination) == OBSOLETE_MARKER) {
        offset = 4U;
        while (offset + 4U <= YCS_PREFS_SECTOR_SIZE - 4U) {
            const uint8_t *record = destination + offset;
            uint32_t span;
            if (word(record) == ERASED_MARKER) {
                break;
            }
            if ((record[0] != 0xFFU && record[0] != 0xACU) ||
                record[2] == 0U) {
                return 0U;
            }
            span = 4U + (((uint32_t)record[2] + 3U) & ~3U);
            if (offset + span > YCS_PREFS_SECTOR_SIZE - 4U) {
                return 0U;
            }
            if (record[0] == 0xFFU && record[1] != changed_id &&
                plan->offsets[record[1]] == 0xFFFFU) {
                return 0U;
            }
            offset += span;
        }
    }
    for (id = 0U; id < 256U; ++id) {
        if (plan->offsets[id] != 0xFFFFU) {
            const uint8_t *record = source + plan->offsets[id];
            uint16_t span = (uint16_t)(4U +
                (((uint16_t)record[2] + 3U) & ~3U));
            if ((uint32_t)next + span + record_size >
                YCS_PREFS_SECTOR_SIZE - 4U) {
                return 0U;
            }
            next = (uint16_t)(next + span);
            ++count;
        }
    }
    plan->next_offset = next;
    plan->record_count = count;
    return 1U;
}

uint8_t ycs_prefs_plan_rollover(const uint8_t *sector_a,
                                const uint8_t *sector_b,
                                uint8_t changed_id,
                                ycs_prefs_rollover_plan_t *plan)
{
    if (changed_id != 1U && (changed_id < 5U || changed_id > 9U)) {
        return 0U;
    }
    return plan_rollover_record(sector_a, sector_b, changed_id, 8U, plan);
}

uint8_t ycs_prefs_plan_rollover_version(const uint8_t *sector_a,
                                        const uint8_t *sector_b,
                                        ycs_prefs_rollover_plan_t *plan)
{
    return plan_rollover_record(sector_a, sector_b, 0U, 12U, plan);
}
