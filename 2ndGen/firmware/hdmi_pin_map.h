#ifndef GEN2_HDMI_PIN_MAP_H
#define GEN2_HDMI_PIN_MAP_H

#include <stdint.h>

enum {
    GEN2_HDMI_UNRESOLVED = 0u,
    GEN2_HDMI_OBSERVED = 1u,
    GEN2_HDMI_INFERRED = 2u
};

/* Mozzwald breakout, skull/logo facing the second-generation tester screen.
 * Reported contact order: B02-B09 = HDMI 1-8; A11-A04 = HDMI 11-18;
 * A02 = HDMI 19. Neither HDMI 9 nor 10 has a confirmed scan contact.
 * Stock scan positions are 10-3 for B02-B09, 11-18 for A11-A04,
 * and 20 for A02. */
uint8_t gen2_hdmi_scan_position(uint8_t hdmi_pin);
uint8_t gen2_hdmi_map_confidence(uint8_t hdmi_pin);

#endif
