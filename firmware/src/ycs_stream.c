#include "ycs_stream.h"

void ycs_stream_reset(ycs_stream_t *stream)
{
    if (stream != 0) {
        stream->count = 0;
        stream->expected = 0;
    }
}

int ycs_stream_feed(ycs_stream_t *stream, uint8_t byte, ycs_frame_t *frame)
{
    uint16_t length;
    if (stream == 0 || frame == 0) {
        return -1;
    }
    if (stream->count == 0 && byte != YCS_FRAME_MARKER) {
        return 0;
    }
    stream->bytes[stream->count++] = byte;
    if (stream->count == 3) {
        length = (uint16_t)(stream->bytes[1] | ((uint16_t)byte << 8));
        if (length == 0 || length > YCS_MAX_PAYLOAD) {
            ycs_stream_reset(stream);
            return -1;
        }
        stream->expected = (uint16_t)(YCS_FRAME_HEADER_SIZE + length);
    }
    if (stream->count == 4 && (byte < 1 || byte > 4)) {
        ycs_stream_reset(stream);
        return -1;
    }
    if (stream->count == 5 && (byte < 1 || byte > 8)) {
        ycs_stream_reset(stream);
        return -1;
    }
    if (stream->expected != 0 && stream->count == stream->expected) {
        int result = ycs_frame_decode(stream->bytes, stream->count, frame);
        ycs_stream_reset(stream);
        return result == 0 ? 1 : -1;
    }
    return 0;
}
