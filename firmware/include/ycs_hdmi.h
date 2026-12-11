#ifndef YCS_HDMI_H
#define YCS_HDMI_H

#include <stdint.h>
#include "ycs_connector_scan.h"

/* Mozzwald HDMI-T824-01 contact map, using the existing Type-C scan.
 * Four HDMI contacts share scan slot 18 and cannot be diagnosed separately. */
uint8_t ycs_hdmi_scan_slot(uint8_t hdmi_pin);
void ycs_hdmi_set_scan(const ycs_type_c_scan_t *scan);
void ycs_hdmi_clear_scan(void);
void ycs_hdmi_draw(void);

#endif
