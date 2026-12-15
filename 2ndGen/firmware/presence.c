/* Stock insertion checks 0xEA88/0xEA58 and edge handler 0x1096C. */
#include "presence.h"

uint8_t gen2_typec_present(const float latest[20])
{
    if (latest == 0)
        return 0u;
    for (unsigned i = 0u; i < 20u; ++i) {
        if (latest[i] < 3.0f)
            return 1u;
    }
    return 0u;
}

uint8_t gen2_lightning_present(const float latest[7])
{
    if (latest == 0)
        return 0u;
    for (unsigned i = 0u; i < 7u; ++i) {
        if (latest[i] < 3.0f)
            return 1u;
    }
    return 0u;
}

Gen2PresenceEvent gen2_presence_poll(Gen2Presence *state,
                                     const float typec_latest[20],
                                     const float lightning_latest[7])
{
    if (state == 0 || typec_latest == 0 || lightning_latest == 0)
        return GEN2_NO_CHANGE;
    const uint8_t typec_now = gen2_typec_present(typec_latest);
    const uint8_t lightning_now = gen2_lightning_present(lightning_latest);
    if (state->typec_inserted != typec_now) {
        state->typec_inserted = typec_now;
        return typec_now ? GEN2_TYPEC_INSERTED : GEN2_TYPEC_REMOVED;
    }
    if (state->lightning_inserted != lightning_now) {
        state->lightning_inserted = lightning_now;
        return lightning_now ? GEN2_LIGHTNING_INSERTED :
                               GEN2_LIGHTNING_REMOVED;
    }
    return GEN2_NO_CHANGE;
}
