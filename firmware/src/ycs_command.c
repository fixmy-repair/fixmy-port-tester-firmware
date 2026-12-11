#include "ycs_command.h"
#include "ycs_version.h"

/* The original initialized RAM byte at 0x1FFF8284 starts at 100 and the
 * model 1, command 1 handler at 0x1248C adds 50 to it on every ping. Its
 * consumer has not been identified, so preserve the state transition. */
static volatile uint8_t ping_counter = 100U;

static void copy_field(uint8_t *dest, const char *text, size_t count)
{
    size_t i;
    for (i = 0; i < count; ++i) {
        dest[i] = (uint8_t)text[i];
    }
}

size_t ycs_command_ping(const ycs_frame_t *request,
                        uint8_t *out, size_t capacity)
{
    static const uint8_t payload[2] = {'O', 'Y'};
    ycs_frame_t response;
    if (request == 0 || out == 0 || request->model != 1U ||
        request->command != 1U) {
        return 0U;
    }
    response.model = 1U;
    response.command = 1U;
    response.arg0 = request->arg0;
    response.arg1 = 0U;
    response.payload = payload;
    response.payload_length = 2U;
    ping_counter = (uint8_t)(ping_counter + 50U);
    return ycs_frame_encode(out, capacity, &response);
}

size_t ycs_command_info(const ycs_frame_t *request,
                        const uint8_t device_id[YCS_DEVICE_ID_SIZE],
                        uint8_t *out, size_t capacity)
{
    uint8_t payload[YCS_INFO_PAYLOAD_SIZE] = {0};
    ycs_frame_t response;
    size_t i;
    if (request == 0 || device_id == 0 || out == 0 ||
        request->model != 1u || request->command != 4u) {
        return 0;
    }
    copy_field(payload, "YCS", 3);
    copy_field(payload + 0x18, "Tail", 4);
    copy_field(payload + 0x30, "Y10.0", 5);
    copy_field(payload + 0x38, YCS_VERSION_TEXT, 7);
    copy_field(payload + 0x40, "24", 2);
    for (i = 0; i < YCS_DEVICE_ID_SIZE; ++i) {
        payload[0x44 + i] = device_id[i];
    }
    response.model = 1;
    response.command = 4;
    response.arg0 = request->arg0;
    response.arg1 = 0;
    response.payload = payload;
    response.payload_length = YCS_INFO_PAYLOAD_SIZE;
    return ycs_frame_encode(out, capacity, &response);
}
