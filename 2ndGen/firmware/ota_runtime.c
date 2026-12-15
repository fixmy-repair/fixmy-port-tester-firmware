/* Application-side updater composition; UART and reset are caller-owned. */
#include "ota_runtime.h"

static void response_packet(uint8_t out[6], uint8_t command, uint8_t status)
{
    out[0] = 0xa5u;
    out[1] = command;
    out[2] = status;
    out[3] = 0u;
    uint16_t crc = ota_packet_crc16(out, 4u, command);
    out[4] = (uint8_t)crc;
    out[5] = (uint8_t)(crc >> 8);
}

void ota_runtime_init(OtaRuntime *runtime, const OtaFlashOps *flash,
                      const uint8_t *staged)
{
    if (runtime == 0)
        return;
    ota_rx_reset(&runtime->rx);
    ota_session_reset(&runtime->session);
    ota_stage_start(&runtime->writer);
    runtime->writer.active = 0u;
    if (flash != 0)
        runtime->flash = *flash;
    else {
        runtime->flash.erase = 0;
        runtime->flash.write = 0;
        runtime->flash.context = 0;
    }
    runtime->staged = staged;
    runtime->reset_after_ack = 0u;
}

int ota_runtime_frame(OtaRuntime *runtime, const uint8_t frame[261],
                      uint8_t response[6])
{
    if (runtime == 0 || frame == 0 || response == 0)
        return 0;
    const uint16_t size = (uint16_t)(frame[3] + 6u);
    const uint16_t crc = ota_packet_crc16(frame, size - 2u, frame[1]);
    if (frame[0] != 0xa5u || frame[size - 2u] != (uint8_t)crc ||
        frame[size - 1u] != (uint8_t)(crc >> 8) ||
        runtime->reset_after_ack)
        return 0;
    if (frame[1] == 0xe1u) {
        if (frame[3] != 0u)
            return 0;
        for (unsigned i = 0; i < 6u; ++i)
            response[i] = frame[i];
        return 6;
    }
    if (frame[1] == 0xfau)
        return 0;
    if (frame[1] < 0xf0u || frame[1] > 0xf5u)
        return 0;
    OtaDecision decision;
    ota_session_plan(&runtime->session, frame, &decision);
    int hardware_ok = 1;
    uint32_t staged_sum = 0u;
    if (decision.kind == OTA_ERASE_STAGE) {
        hardware_ok = ota_erase_stage(&runtime->flash);
        if (hardware_ok)
            ota_stage_start(&runtime->writer);
    } else if (decision.kind == OTA_WRITE_STAGE ||
               decision.kind == OTA_WRITE_FINAL) {
        hardware_ok = ota_stage_append(&runtime->writer, frame + 4u,
                                       decision.length, &runtime->flash);
        if (hardware_ok && decision.kind == OTA_WRITE_FINAL) {
            hardware_ok = ota_stage_finish(&runtime->writer,
                                           runtime->session.image_size,
                                           &runtime->flash);
            if (hardware_ok && runtime->staged != 0)
                staged_sum = ota_byte_sum(runtime->staged,
                                          runtime->session.image_size);
            else
                hardware_ok = 0;
        }
    } else if (decision.kind == OTA_COMMIT_BOOT) {
        uint8_t record[8];
        OtaStageCheck check = {
            runtime->session.staged_bytes,
            runtime->session.image_size,
            runtime->session.image_checksum,
        };
        hardware_ok = runtime->staged != 0 &&
            ota_prepare_boot_record(record, runtime->staged, &check) &&
            ota_write_boot_record(record, &runtime->flash);
    }
    uint8_t status = ota_session_complete(&runtime->session, &decision,
                                           (uint8_t)hardware_ok, staged_sum);
    if (!hardware_ok)
        runtime->writer.active = 0u;
    response_packet(response, frame[1], status);
    if (decision.kind == OTA_COMMIT_BOOT && status == 0x80u)
        runtime->reset_after_ack = 1u;
    return 6;
}

int ota_runtime_feed(OtaRuntime *runtime, uint8_t byte, uint8_t response[6])
{
    if (runtime == 0 || response == 0)
        return 0;
    const int state = ota_rx_feed(&runtime->rx, byte);
    if (state == 1 || state == 2)
        return ota_runtime_frame(runtime, runtime->rx.frame, response);
    return 0;
}
