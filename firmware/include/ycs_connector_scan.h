#ifndef YCS_CONNECTOR_SCAN_H
#define YCS_CONNECTOR_SCAN_H

#include <stdint.h>

typedef enum {
    YCS_CONNECTOR_NONE = 0,
    YCS_CONNECTOR_TYPE_C = 1,
    YCS_CONNECTOR_LIGHTNING = 2,
} ycs_connector_kind_t;

typedef struct {
    /* Original SRAM layout at 0x1FFF8560: 0..6, 8..14, 16..18 used. */
    float millivolts[19];
} ycs_type_c_scan_t;

typedef struct {
    /* Original SRAM layout at 0x1FFF85C0: seven channel readings. */
    float millivolts[7];
} ycs_lightning_scan_t;

/* Configure the three test drive pins. This must precede any scan call. */
void ycs_connector_scan_init(void);
/* Reconstructed 0x11870. Returns 0 while in states >= 3. */
ycs_connector_kind_t ycs_connector_detect(uint8_t state);
/* Detect a single grounded or diode-connected contact on the active test
 * page. The original multi-contact classifier above remains available for
 * comparison; this broader trigger is experimental until board validation. */
ycs_connector_kind_t ycs_connector_detect_activity(uint8_t state);
/* Reconstructed sampling order from 0x1D454. These drive the connector test
 * circuit; the offline prototype is not ready to run on hardware. */
void ycs_connector_scan_type_c(ycs_type_c_scan_t *out);
void ycs_connector_scan_lightning(ycs_lightning_scan_t *out);

#endif
