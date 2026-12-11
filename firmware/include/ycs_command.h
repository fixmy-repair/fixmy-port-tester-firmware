#ifndef YCS_COMMAND_H
#define YCS_COMMAND_H

#include "ycs_frame.h"

#define YCS_INFO_PAYLOAD_SIZE 92u
#define YCS_DEVICE_ID_SIZE 24u

/* Model 1 / command 1 reply at dispatcher 0x1248C. */
size_t ycs_command_ping(const ycs_frame_t *request,
                        uint8_t *out, size_t capacity);

/* Encodes the observed model 1, command 4 identity response.
 * This form accepts a supplied device ID for offline checks. */
size_t ycs_command_info(const ycs_frame_t *request,
                        const uint8_t device_id[YCS_DEVICE_ID_SIZE],
                        uint8_t *out, size_t capacity);

/* Reads the chip's 96-bit unique ID and formats it as in original 0x13140. */
size_t ycs_command_info_from_chip(const ycs_frame_t *request,
                                  uint8_t *out, size_t capacity);

#endif
