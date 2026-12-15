#include "hdmi_pin_map.h"

static const uint8_t scan_position[20] = {
    0u, 10u, 9u, 8u, 7u, 6u, 5u, 4u, 3u, 0u, 0u,
    11u, 12u, 13u, 14u, 15u, 16u, 17u, 18u, 20u
};

static const uint8_t confidence[20] = {
    GEN2_HDMI_UNRESOLVED,
    GEN2_HDMI_OBSERVED, GEN2_HDMI_OBSERVED,
    GEN2_HDMI_OBSERVED, GEN2_HDMI_OBSERVED,
    GEN2_HDMI_OBSERVED, GEN2_HDMI_OBSERVED,
    GEN2_HDMI_OBSERVED, GEN2_HDMI_OBSERVED,
    GEN2_HDMI_UNRESOLVED, GEN2_HDMI_UNRESOLVED,
    GEN2_HDMI_OBSERVED, GEN2_HDMI_OBSERVED,
    GEN2_HDMI_OBSERVED, GEN2_HDMI_OBSERVED,
    GEN2_HDMI_OBSERVED, GEN2_HDMI_OBSERVED,
    GEN2_HDMI_OBSERVED, GEN2_HDMI_OBSERVED,
    GEN2_HDMI_OBSERVED
};

uint8_t gen2_hdmi_scan_position(uint8_t hdmi_pin)
{
    return hdmi_pin >= 1u && hdmi_pin <= 19u ?
        scan_position[hdmi_pin] : 0u;
}

uint8_t gen2_hdmi_map_confidence(uint8_t hdmi_pin)
{
    return hdmi_pin >= 1u && hdmi_pin <= 19u ?
        confidence[hdmi_pin] : GEN2_HDMI_UNRESOLVED;
}
