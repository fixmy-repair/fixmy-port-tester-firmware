/* Isolated reconstruction of original 0x1248C model-4 update commands.
 * The default application does not call this module. */
#include "ycs_update_protocol.h"

static size_t acknowledge(const ycs_frame_t *request, uint8_t success,
                          uint8_t *out, size_t capacity)
{
    uint8_t payload = success != 0U ? (uint8_t)'Y' : (uint8_t)'N';
    ycs_frame_t response = {4U, request->command, request->arg0, 1U,
                            &payload, 1U};
    return ycs_frame_encode(out, capacity, &response);
}

int ycs_update_handle(ycs_update_state_t *state,
                      const ycs_frame_t *request,
                      const ycs_update_io_t *io,
                      uint8_t *response, size_t capacity,
                      size_t *response_size, uint8_t *restart)
{
    uint32_t address;
    uint8_t readback[YCS_UPDATE_BLOCK_BYTES];
    uint8_t equal;
    uint16_t i;
    if (state == 0 || request == 0 || response == 0 ||
        response_size == 0 || restart == 0) {
        return -1;
    }
    *response_size = 0U;
    *restart = 0U;
    if (request->model != 4U ||
        (request->command != 2U && request->command != 3U &&
         request->command != 8U)) {
        return 0;
    }
    if (request->command == 2U) {
        if (io == 0 || io->save_boot_flag == 0) {
            return -1;
        }
        if (io->save_boot_flag(io->context, 0x11U) == 0) {
            *restart = 1U;
            return 1;
        }
        *response_size = acknowledge(request, 0U, response, capacity);
        return *response_size != 0U ? 1 : -1;
    }
    if (request->command == 8U) {
        uint32_t bytes;
        if (request->payload == 0 || request->payload_length < 4U) {
            return -1;
        }
        bytes = (uint32_t)request->payload[0] |
                ((uint32_t)request->payload[1] << 8) |
                ((uint32_t)request->payload[2] << 16) |
                ((uint32_t)request->payload[3] << 24);
        state->expected_blocks = bytes / YCS_UPDATE_BLOCK_BYTES +
            (bytes % YCS_UPDATE_BLOCK_BYTES != 0U);
        *response_size = acknowledge(request, 1U, response, capacity);
        return *response_size != 0U ? 1 : -1;
    }
    if (request->payload == 0 || request->payload_length == 0U ||
        request->payload_length > YCS_UPDATE_BLOCK_BYTES || io == 0 ||
        io->erase_sector == 0 || io->program == 0 || io->read == 0 ||
        io->delay_ms == 0) {
        return -1;
    }
    address = (uint32_t)request->arg0 * YCS_UPDATE_BLOCK_BYTES;
    if ((request->arg0 & 7U) == 0U) {
        (void)io->erase_sector(io->context, address);
    }
    (void)io->program(io->context, address, request->payload,
                      request->payload_length);
    io->delay_ms(io->context, 50U);
    equal = io->read(io->context, address, readback,
                     request->payload_length) == 0;
    if (equal != 0U) {
        for (i = 0U; i < request->payload_length; ++i) {
            if (readback[i] != request->payload[i]) {
                equal = 0U;
            }
        }
    }
    *response_size = acknowledge(request, equal, response, capacity);
    if (state->expected_blocks != 0U &&
        request->arg0 == state->expected_blocks - 1U) {
        *restart = 1U;
    }
    return *response_size != 0U ? 1 : -1;
}
