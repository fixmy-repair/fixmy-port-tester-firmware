/* Portable application-side updater logic recovered from USBFIX_V0.4.6.
 * Flash erase/write, UART transport, reset, and bootloader behavior are
 * deliberately outside this module until hardware validation is possible.
 */
#include "ota_model.h"

static uint16_t crc_accumulate(uint8_t byte, uint16_t crc)
{
    uint8_t value = (uint8_t)(byte ^ (uint8_t)crc);
    value ^= (uint8_t)(value << 4);
    return (uint16_t)((crc >> 8) ^ ((uint16_t)value << 8) ^
                      ((uint16_t)value << 3) ^ (value >> 4));
}

static uint16_t crc_with_trailer(const uint8_t *data, uint32_t length,
                                 uint8_t trailer)
{
    uint16_t crc = 0xffffu;
    for (uint32_t i = 0; i < length; ++i)
        crc = crc_accumulate(data[i], crc);
    return crc_accumulate(trailer, crc);
}

uint16_t ota_packet_crc16(const uint8_t *body, uint32_t length,
                          uint8_t command)
{
    return crc_with_trailer(body, length, (uint8_t)(0xffu - command));
}

uint16_t ota_staged_crc16(const uint8_t *payload, uint32_t length)
{
    return crc_with_trailer(payload, (uint16_t)length, 0x7cu);
}

uint32_t ota_byte_sum(const uint8_t *payload, uint32_t length)
{
    uint32_t sum = 0u;
    for (uint32_t i = 0; i < length; ++i)
        sum += payload[i];
    return sum;
}

void ota_rx_reset(OtaRx *rx)
{
    if (rx != 0)
        rx->used = 0u;
}

int ota_rx_feed(OtaRx *rx, uint8_t byte)
{
    if (rx == 0)
        return 0;
    if (rx->used == 0u && byte != 0xa5u)
        return 0;
    if (rx->used >= sizeof(rx->frame)) {
        rx->used = 0u;
        return -1;
    }
    rx->frame[rx->used++] = byte;
    if (rx->used < 4u || rx->used < (uint16_t)(rx->frame[3] + 6u))
        return 0;
    rx->used = 0u;
    const uint16_t size = (uint16_t)(rx->frame[3] + 6u);
    const uint16_t expected = ota_packet_crc16(rx->frame, size - 2u,
                                                rx->frame[1]);
    const uint16_t received = (uint16_t)(rx->frame[size - 2u] |
                                          (uint16_t)rx->frame[size - 1u] << 8);
    if (expected != received)
        return -1;
    const uint8_t command = rx->frame[1];
    if (command == 0xe1u)
        return 2;
    if ((command >= 0xf0u && command <= 0xf5u) || command == 0xfau)
        return 1;
    return -2;
}

int ota_prepare_boot_record(uint8_t out[8], const uint8_t *staged,
                            const OtaStageCheck *check)
{
    /* Application flash is 0x5000–0x27fff; staging starts at 0x28000. */
    if (out == 0 || staged == 0 || check == 0 ||
        check->staged_size < 0x300u ||
        check->staged_size > 0x23000u ||
        check->staged_size != check->descriptor_size ||
        ota_byte_sum(staged, check->staged_size) !=
            check->descriptor_checksum)
        return 0;
    const uint16_t crc = ota_staged_crc16(staged, check->staged_size);
    out[0] = 0x5au;
    out[1] = (uint8_t)crc;
    out[2] = (uint8_t)(crc >> 8);
    for (unsigned i = 0; i < 4u; ++i)
        out[3u + i] = (uint8_t)(check->staged_size >> (8u * i));
    out[7] = 0u;
    return 1;
}
