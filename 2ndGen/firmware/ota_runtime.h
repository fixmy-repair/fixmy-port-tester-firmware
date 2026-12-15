#ifndef GEN2_OTA_RUNTIME_H
#define GEN2_OTA_RUNTIME_H

#include "ota_flash_plan.h"
#include "ota_model.h"
#include "ota_session.h"

typedef struct {
    OtaRx rx;
    OtaSession session;
    OtaStageWriter writer;
    OtaFlashOps flash;
    const uint8_t *staged;
    uint8_t reset_after_ack;
} OtaRuntime;

void ota_runtime_init(OtaRuntime *runtime, const OtaFlashOps *flash,
                      const uint8_t *staged);
/* Returns 6 when a complete response is ready, 0 otherwise. Transmit the
 * response before honoring reset_after_ack. Staged points at flash 0x28000
 * in the target application; no bootloader flash address is used here. */
int ota_runtime_feed(OtaRuntime *runtime, uint8_t byte, uint8_t response[6]);
int ota_runtime_frame(OtaRuntime *runtime, const uint8_t frame[261],
                      uint8_t response[6]);

#endif
