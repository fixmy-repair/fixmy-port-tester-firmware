#ifndef YCS_PREFS_LOG_H
#define YCS_PREFS_LOG_H

#include <stdint.h>

#define YCS_PREFS_SECTOR_SIZE 0x2000U
#define YCS_PREFS_SECTOR_A 0xA000U
#define YCS_PREFS_SECTOR_B 0xC000U

typedef struct {
    uint32_t address;
    uint32_t previous_address;
    uint8_t record[8];
    uint8_t needs_marker;
    uint8_t unchanged;
} ycs_prefs_byte_plan_t;

typedef struct {
    uint32_t address;
    uint32_t previous_address;
    uint8_t record[12];
    uint8_t needs_marker;
    uint8_t unchanged;
} ycs_prefs_version_plan_t;

typedef struct {
    uint32_t source_base;
    uint32_t destination_base;
    uint16_t offsets[256];
    uint16_t next_offset;
    uint16_t record_count;
} ycs_prefs_rollover_plan_t;

/* Plan the original one-byte append operation against snapshots of both
 * sectors. This module never programs or erases flash. Returns 1 when an
 * append slot exists, 0 if a sector change/compaction is needed. */
uint8_t ycs_prefs_plan_byte(const uint8_t *sector_a,
                            const uint8_t *sector_b,
                            uint8_t id, uint8_t value,
                            ycs_prefs_byte_plan_t *plan);

/* The original 0x12928 record layout: FF, ID, length, XOR, payload, padding. */
void ycs_prefs_encode_byte(uint8_t id, uint8_t value, uint8_t record[8]);

/* ID 0 stores seven ASCII digits in a twelve-byte aligned record. */
void ycs_prefs_encode_version(const uint8_t version[7], uint8_t record[12]);
uint8_t ycs_prefs_plan_version(const uint8_t *sector_a,
                               const uint8_t *sector_b,
                               const uint8_t version[7],
                               ycs_prefs_version_plan_t *plan);

/* Prepare a lossless rollover from one complete log to the other sector.
 * offsets[id] is the source-sector offset of its first active record, or
 * 0xFFFF. The changed setting is omitted so its new value can be appended.
 * Rejects ambiguous markers, torn records, and a destination too small for
 * all retained records plus the new eight-byte setting. Does not write flash. */
uint8_t ycs_prefs_plan_rollover(const uint8_t *sector_a,
                                const uint8_t *sector_b,
                                uint8_t changed_id,
                                ycs_prefs_rollover_plan_t *plan);

uint8_t ycs_prefs_plan_rollover_version(const uint8_t *sector_a,
                                        const uint8_t *sector_b,
                                        ycs_prefs_rollover_plan_t *plan);

#endif
