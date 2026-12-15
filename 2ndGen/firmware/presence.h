#ifndef GEN2_PRESENCE_H
#define GEN2_PRESENCE_H

#include <stdint.h>

/* The stock app checks seven Lightning slots and twenty Type-C slots at
 * 3.0 V. These are scan results, not HDMI pass/fail judgments. */
typedef struct {
    uint8_t lightning_inserted;
    uint8_t typec_inserted;
} Gen2Presence;

typedef enum {
    GEN2_NO_CHANGE = 0,
    GEN2_TYPEC_INSERTED,
    GEN2_TYPEC_REMOVED,
    GEN2_LIGHTNING_INSERTED,
    GEN2_LIGHTNING_REMOVED
} Gen2PresenceEvent;

uint8_t gen2_typec_present(const float latest[20]);
uint8_t gen2_lightning_present(const float latest[7]);

/* Stock 0x1096C processes a Type-C edge first and defers a simultaneous
 * Lightning edge to the following poll. The caller owns display/test actions. */
Gen2PresenceEvent gen2_presence_poll(Gen2Presence *state,
                                     const float typec_latest[20],
                                     const float lightning_latest[7]);

#endif
