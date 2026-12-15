/* Hardware-independent command decisions for the second-generation updater.
 * Actions are intentionally two-phase so a failed flash operation cannot
 * advance the staging cursor or authorize a boot-record write.
 */
#include "ota_session.h"

static uint32_t little_u32(const uint8_t *bytes)
{
    return (uint32_t)bytes[0] | (uint32_t)bytes[1] << 8 |
           (uint32_t)bytes[2] << 16 | (uint32_t)bytes[3] << 24;
}

void ota_session_reset(OtaSession *session)
{
    if (session == 0)
        return;
    session->image_size = 0u;
    session->image_checksum = 0u;
    session->staged_bytes = 0u;
    session->active = 0u;
    session->descriptor_valid = 0u;
    session->final_verified = 0u;
    session->next_frame = 0u;
}

void ota_session_plan(OtaSession *session, const uint8_t frame[261],
                      OtaDecision *decision)
{
    if (decision == 0)
        return;
    decision->offset = 0u;
    decision->length = 0u;
    decision->kind = OTA_NO_ACTION;
    decision->status = 0xebu;
    if (session == 0 || frame == 0 || frame[0] != 0xa5u)
        return;
    const uint8_t command = frame[1];
    const uint8_t index = frame[2];
    const uint8_t length = frame[3];
    if (command == 0xf0u && index == 0x5au && length == 0u) {
        /* An interrupted erase must not leave a prior verified image ready. */
        ota_session_reset(session);
        decision->kind = OTA_ERASE_STAGE;
        return;
    }
    if (command == 0xf1u && index < 2u && length == 0u) {
        decision->status = session->active ? 0x80u : 0xeau;
        return;
    }
    if (command == 0xf2u) {
        if (!session->active) {
            decision->status = 0xeau;
            return;
        }
        if (index != 0x5au || length != 16u || frame[4] != 21u ||
            frame[6] != 0u || frame[7] != 0u) {
            decision->status = 0xe5u;
            return;
        }
        const uint32_t size = little_u32(frame + 8);
        if (size < 0x300u || size > 0x23000u) {
            decision->status = 0xe5u;
            return;
        }
        session->image_size = size;
        session->image_checksum = little_u32(frame + 16);
        session->staged_bytes = 0u;
        session->next_frame = 0u;
        session->descriptor_valid = 1u;
        session->final_verified = 0u;
        decision->status = 0x82u;
        return;
    }
    if (command == 0xf3u || command == 0xf4u) {
        if (!session->active || !session->descriptor_valid) {
            decision->status = 0xeau;
            return;
        }
        if (session->final_verified) {
            decision->status = 0xebu;
            return;
        }
        if (command == 0xf3u && index != session->next_frame) {
            decision->status = 0xe3u;
            return;
        }
        if (command == 0xf4u && index != 0xa5u) {
            decision->status = 0xebu;
            return;
        }
        if (command == 0xf3u && length >= 0xf8u) {
            decision->status = 0xe4u;
            return;
        }
        if (session->staged_bytes > session->image_size ||
            (uint32_t)length > session->image_size - session->staged_bytes ||
            (command == 0xf4u &&
             (uint32_t)length != session->image_size - session->staged_bytes)) {
            decision->status = 0xe5u;
            return;
        }
        decision->offset = session->staged_bytes;
        decision->length = length;
        decision->kind = command == 0xf3u ? OTA_WRITE_STAGE : OTA_WRITE_FINAL;
        return;
    }
    if (command == 0xf5u) {
        if (!session->active) {
            decision->status = 0xeau;
            return;
        }
        if (index != 0xa5u || length != 0u)
            return;
        if (!session->final_verified) {
            decision->status = 0xe7u;
            return;
        }
        decision->kind = OTA_COMMIT_BOOT;
    }
}

uint8_t ota_session_complete(OtaSession *session,
                             const OtaDecision *decision,
                             uint8_t hardware_ok, uint32_t staged_byte_sum)
{
    if (session == 0 || decision == 0)
        return 0xebu;
    if (decision->kind == OTA_NO_ACTION)
        return decision->status;
    if (!hardware_ok) {
        /* A partial flash write cannot safely resume at the old cursor. */
        ota_session_reset(session);
        return 0xe5u;
    }
    if (decision->kind == OTA_ERASE_STAGE) {
        ota_session_reset(session);
        session->active = 1u;
        return 0x80u;
    }
    if (decision->kind == OTA_WRITE_STAGE) {
        session->staged_bytes += decision->length;
        ++session->next_frame;
        return 0x80u;
    }
    if (decision->kind == OTA_WRITE_FINAL) {
        session->staged_bytes += decision->length;
        if (session->staged_bytes != session->image_size ||
            staged_byte_sum != session->image_checksum)
            return 0xe7u;
        session->final_verified = 1u;
        return 0x80u;
    }
    if (decision->kind == OTA_COMMIT_BOOT) {
        ota_session_reset(session);
        return 0x80u;
    }
    return 0xebu;
}
