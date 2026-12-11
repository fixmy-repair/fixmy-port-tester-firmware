#ifndef YCS_PREFS_STORE_H
#define YCS_PREFS_STORE_H

#include <stdint.h>
#include "ycs_prefs_log.h"

typedef int (*ycs_prefs_program_t)(void *context, uint32_t address,
                                   const uint8_t *bytes, uint32_t length);
typedef int (*ycs_prefs_erase_t)(void *context, uint32_t sector_address);

typedef struct {
    const uint8_t *sector_a;
    const uint8_t *sector_b;
    ycs_prefs_program_t program;
    void *context;
    ycs_prefs_erase_t erase;
} ycs_prefs_store_t;

typedef enum {
    YCS_PREFS_WRITTEN = 0,
    YCS_PREFS_UNCHANGED = 1,
    YCS_PREFS_NEEDS_ROLLOVER = 2,
    YCS_PREFS_IO_ERROR = 3,
    YCS_PREFS_INVALID = 4,
} ycs_prefs_result_t;

/* Commit preference ID 1 (boot flag) or menu IDs 5..9 using aligned words. Caller owns
 * flash-controller unlock/lock. Rollover is reported without erasing flash. */
ycs_prefs_result_t ycs_prefs_commit_byte(const ycs_prefs_store_t *store,
                                          uint8_t id, uint8_t value);

/* Commit a validated one-sector rollover with the changed byte included.
 * Copies all other active IDs before retiring the source. Requires erase. */
ycs_prefs_result_t ycs_prefs_rollover_byte(const ycs_prefs_store_t *store,
                                            uint8_t id, uint8_t value);

/* Offline-testable seven-byte ID 0 version record path. The hardware adapter
 * keeps this disabled in the default image until full-flash backup. */
ycs_prefs_result_t ycs_prefs_commit_version(const ycs_prefs_store_t *store,
                                             const uint8_t version[7]);
ycs_prefs_result_t ycs_prefs_rollover_version(const ycs_prefs_store_t *store,
                                               const uint8_t version[7]);

#endif
