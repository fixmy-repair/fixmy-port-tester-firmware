#ifndef YCS_FRAME_H
#define YCS_FRAME_H

#include <stddef.h>
#include <stdint.h>

#define YCS_FRAME_MARKER 0xDAu
#define YCS_FRAME_HEADER_SIZE 8u

/* A view into the supplied packet buffer. Keep that buffer alive while using it. */
typedef struct {
    uint8_t model;
    uint8_t command;
    uint8_t arg0;
    uint8_t arg1;
    const uint8_t *payload;
    uint16_t payload_length;
} ycs_frame_t;

/* Returns 0 on success; rejects incomplete, oversized, and corrupt frames. */
int ycs_frame_decode(const uint8_t *bytes, size_t byte_count, ycs_frame_t *frame);

/* Returns encoded byte count, or 0 if the output buffer is too small. */
size_t ycs_frame_encode(uint8_t *out, size_t capacity, const ycs_frame_t *frame);

#endif
