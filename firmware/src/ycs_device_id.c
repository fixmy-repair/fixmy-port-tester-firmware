#include "ycs_command.h"
#include "hc32_ll_efm.h"

size_t ycs_command_info_from_chip(const ycs_frame_t *request,
                                  uint8_t *out, size_t capacity)
{
    static const char hex[] = "0123456789ABCDEF";
    stc_efm_unique_id_t uid;
    uint32_t words[3];
    uint8_t id[YCS_DEVICE_ID_SIZE];
    size_t i;
    EFM_GetUID(&uid);
    words[0] = uid.u32UniqueID0;
    words[1] = uid.u32UniqueID1;
    words[2] = uid.u32UniqueID2;
    for (i = 0; i < 12u; ++i) {
        uint8_t value = (uint8_t)(words[i / 4u] >> (24u - (i % 4u) * 8u));
        id[2u * i] = (uint8_t)hex[value >> 4];
        id[2u * i + 1u] = (uint8_t)hex[value & 0x0fu];
    }
    return ycs_command_info(request, id, out, capacity);
}
