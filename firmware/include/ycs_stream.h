#ifndef YCS_STREAM_H
#define YCS_STREAM_H

#include "ycs_frame.h"

#define YCS_MAX_PAYLOAD 0x500u
#define YCS_MAX_FRAME (YCS_FRAME_HEADER_SIZE + YCS_MAX_PAYLOAD)

typedef struct {
    uint8_t bytes[YCS_MAX_FRAME];
    uint16_t count;
    uint16_t expected;
} ycs_stream_t;

/* A complete frame view remains valid until the next call to feed. */
int ycs_stream_feed(ycs_stream_t *stream, uint8_t byte, ycs_frame_t *frame);
void ycs_stream_reset(ycs_stream_t *stream);

#endif
