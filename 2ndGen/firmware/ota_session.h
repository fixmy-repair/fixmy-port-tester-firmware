#ifndef GEN2_OTA_SESSION_H
#define GEN2_OTA_SESSION_H

#include <stdint.h>

typedef struct {
    uint32_t image_size;
    uint32_t image_checksum;
    uint32_t staged_bytes;
    uint8_t active;
    uint8_t descriptor_valid;
    uint8_t final_verified;
    uint8_t next_frame;
} OtaSession;

enum {
    OTA_NO_ACTION = 0,
    OTA_ERASE_STAGE = 1,
    OTA_WRITE_STAGE = 2,
    OTA_WRITE_FINAL = 3,
    OTA_COMMIT_BOOT = 4,
};

typedef struct {
    uint32_t offset;
    uint16_t length;
    uint8_t kind;
    uint8_t status;
} OtaDecision;

void ota_session_reset(OtaSession *session);

/* Call after ota_rx_feed accepts a complete packet. The caller performs any
 * requested hardware action, then calls ota_session_complete. No flash is
 * touched by this model. For F5, the caller must also prepare and verify the
 * boot record before reporting success; reset only after ACK is transmitted. */
void ota_session_plan(OtaSession *session, const uint8_t frame[261],
                      OtaDecision *decision);
uint8_t ota_session_complete(OtaSession *session,
                             const OtaDecision *decision,
                             uint8_t hardware_ok, uint32_t staged_byte_sum);

#endif
