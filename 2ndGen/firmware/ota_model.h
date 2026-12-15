#ifndef GEN2_OTA_MODEL_H
#define GEN2_OTA_MODEL_H

#include <stdint.h>

/* Stock serial-packet CRC16, including its command-complement trailer. */
uint16_t ota_packet_crc16(const uint8_t *body, uint32_t length,
                          uint8_t command);

/* Stock boot-record CRC16: the decompiled call truncates length to 16 bits. */
uint16_t ota_staged_crc16(const uint8_t *payload, uint32_t length);

uint32_t ota_byte_sum(const uint8_t *payload, uint32_t length);

typedef struct {
    uint16_t used;
    uint8_t frame[261];
} OtaRx;

/* Feed one UART byte. 0 means incomplete or ignored; 1 is a valid update
 * packet, 2 is a valid E1 echo request, -1 is a bad CRC, and -2 is an
 * unsupported command. The complete packet remains in frame until the next
 * byte is fed. The command, frame index, and data length are frame[1..3]. */
int ota_rx_feed(OtaRx *rx, uint8_t byte);
void ota_rx_reset(OtaRx *rx);

typedef struct {
    uint32_t staged_size;
    uint32_t descriptor_size;
    uint32_t descriptor_checksum;
} OtaStageCheck;

/* Prepare, but never write, the eight-byte boot record. A caller must write
 * it only after an accepted final image packet. This function rejects a
 * descriptor mismatch and any image crossing the 0x28000 staging boundary.
 * It performs no flash operation and cannot verify the unread bootloader. */
int ota_prepare_boot_record(uint8_t out[8], const uint8_t *staged,
                            const OtaStageCheck *check);

#endif
