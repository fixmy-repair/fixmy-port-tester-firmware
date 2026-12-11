#ifndef YCS_UPDATE_PROTOCOL_H
#define YCS_UPDATE_PROTOCOL_H

#include "ycs_frame.h"

/* Source-level reconstruction of the application dispatcher at 0x1248C.
 * This module has no direct EFM access and is not called by the trial app. */
#define YCS_UPDATE_BLOCK_BYTES 1024U

typedef struct {
    uint32_t expected_blocks;
} ycs_update_state_t;

typedef struct {
    void *context;
    int (*save_boot_flag)(void *context, uint8_t value);
    int (*erase_sector)(void *context, uint32_t address);
    int (*program)(void *context, uint32_t address,
                   const uint8_t *data, uint16_t length);
    int (*read)(void *context, uint32_t address,
                uint8_t *data, uint16_t length);
    void (*delay_ms)(void *context, uint32_t duration);
} ycs_update_io_t;

/* Returns 1 for a handled command, 0 for an unrelated command, -1 for an
 * invalid command or missing callback. response_size can be zero when boot
 * entry succeeds. restart requests a jump through the address-zero vectors
 * after the response has been sent, as in the original application. */
int ycs_update_handle(ycs_update_state_t *state,
                      const ycs_frame_t *request,
                      const ycs_update_io_t *io,
                      uint8_t *response, size_t capacity,
                      size_t *response_size, uint8_t *restart);

#endif
