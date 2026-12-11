#include "ycs_frame.h"

static uint8_t payload_xor(const uint8_t *payload, uint16_t length)
{
    uint8_t result = 0;
    uint16_t index;
    for (index = 0; index < length; ++index) {
        result ^= payload[index];
    }
    return result;
}

int ycs_frame_decode(const uint8_t *bytes, size_t byte_count, ycs_frame_t *frame)
{
    uint16_t payload_length;
    if (bytes == 0 || frame == 0 || byte_count < YCS_FRAME_HEADER_SIZE ||
        bytes[0] != YCS_FRAME_MARKER) {
        return -1;
    }
    payload_length = (uint16_t)((uint16_t)bytes[1] | ((uint16_t)bytes[2] << 8));
    if (payload_length == 0 || byte_count != (size_t)payload_length + YCS_FRAME_HEADER_SIZE ||
        bytes[7] != payload_xor(bytes + YCS_FRAME_HEADER_SIZE, payload_length)) {
        return -1;
    }
    frame->model = bytes[3];
    frame->command = bytes[4];
    frame->arg0 = bytes[5];
    frame->arg1 = bytes[6];
    frame->payload = bytes + YCS_FRAME_HEADER_SIZE;
    frame->payload_length = payload_length;
    return 0;
}

size_t ycs_frame_encode(uint8_t *out, size_t capacity, const ycs_frame_t *frame)
{
    size_t index;
    size_t total;
    if (out == 0 || frame == 0 || frame->payload == 0 || frame->payload_length == 0) {
        return 0;
    }
    total = (size_t)frame->payload_length + YCS_FRAME_HEADER_SIZE;
    if (capacity < total) {
        return 0;
    }
    out[0] = YCS_FRAME_MARKER;
    out[1] = (uint8_t)frame->payload_length;
    out[2] = (uint8_t)(frame->payload_length >> 8);
    out[3] = frame->model;
    out[4] = frame->command;
    out[5] = frame->arg0;
    out[6] = frame->arg1;
    out[7] = payload_xor(frame->payload, frame->payload_length);
    for (index = 0; index < frame->payload_length; ++index) {
        out[YCS_FRAME_HEADER_SIZE + index] = frame->payload[index];
    }
    return total;
}
