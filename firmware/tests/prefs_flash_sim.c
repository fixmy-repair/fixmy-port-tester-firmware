/* Word-program simulation used only by test_prefs_log.py. */
#include "ycs_prefs_store.h"

typedef struct {
    uint8_t *flash;
    int32_t fail_step;
    int32_t calls;
} sim_context_t;

static int sim_program(void *opaque, uint32_t address,
                       const uint8_t *bytes, uint32_t length)
{
    sim_context_t *context = (sim_context_t *)opaque;
    uint32_t i;
    if (address < YCS_PREFS_SECTOR_A ||
        address + length > YCS_PREFS_SECTOR_B + YCS_PREFS_SECTOR_SIZE ||
        (address & 3U) != 0U || (length & 3U) != 0U) {
        return -1;
    }
    if (++context->calls == context->fail_step) {
        return -1;
    }
    if (context->fail_step < 0 && context->calls == -context->fail_step &&
        (length == 8U || length == 12U)) {
        /* Simulate power loss between the header and payload word. */
        for (i = 0U; i < 4U; ++i) {
            context->flash[address - YCS_PREFS_SECTOR_A + i] &= bytes[i];
        }
        return -1;
    }
    for (i = 0U; i < length; ++i) {
        context->flash[address - YCS_PREFS_SECTOR_A + i] &= bytes[i];
    }
    return 0;
}

static int sim_erase(void *opaque, uint32_t address)
{
    sim_context_t *context = (sim_context_t *)opaque;
    uint32_t offset;
    if (address != YCS_PREFS_SECTOR_A && address != YCS_PREFS_SECTOR_B) {
        return -1;
    }
    if (++context->calls == context->fail_step) {
        return -1;
    }
    offset = address - YCS_PREFS_SECTOR_A;
    for (uint32_t i = 0U; i < YCS_PREFS_SECTOR_SIZE; ++i) {
        context->flash[offset + i] = 0xFFU;
    }
    return 0;
}

int ycs_test_commit(uint8_t *flash, uint8_t id, uint8_t value,
                    int32_t fail_step)
{
    sim_context_t context = {flash, fail_step, 0};
    ycs_prefs_store_t store = {
        flash, flash + YCS_PREFS_SECTOR_SIZE, sim_program, &context, sim_erase,
    };
    ycs_prefs_result_t result = ycs_prefs_commit_byte(&store, id, value);
    if (result == YCS_PREFS_NEEDS_ROLLOVER) {
        result = ycs_prefs_rollover_byte(&store, id, value);
    }
    return (int)result;
}

int ycs_test_rollover(uint8_t *flash, uint8_t id, uint8_t value,
                      int32_t fail_step)
{
    sim_context_t context = {flash, fail_step, 0};
    ycs_prefs_store_t store = {
        flash, flash + YCS_PREFS_SECTOR_SIZE, sim_program, &context, sim_erase,
    };
    return (int)ycs_prefs_rollover_byte(&store, id, value);
}

int ycs_test_commit_version(uint8_t *flash, const uint8_t version[7],
                            int32_t fail_step)
{
    sim_context_t context = {flash, fail_step, 0};
    ycs_prefs_store_t store = {
        flash, flash + YCS_PREFS_SECTOR_SIZE, sim_program, &context, sim_erase,
    };
    ycs_prefs_result_t result = ycs_prefs_commit_version(&store, version);
    if (result == YCS_PREFS_NEEDS_ROLLOVER) {
        result = ycs_prefs_rollover_version(&store, version);
    }
    return (int)result;
}
