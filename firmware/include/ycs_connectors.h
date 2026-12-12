#ifndef YCS_CONNECTORS_H
#define YCS_CONNECTORS_H

#include "ycs_connector_scan.h"

/* Static artwork and pin labels reconstructed from 0x18DE0 and 0x1C1BC.
 * Electrical pin test results require the separate detection routines. */
void ycs_connectors_draw_type_c(void);
void ycs_connectors_draw_lightning(void);
/* Transient centered overlay drawn by original 0x1CE74 before a scan. */
void ycs_connectors_draw_test(void);
/* Result layouts from 0x1C314 and 0x18F18. Pass the corresponding scan. */
void ycs_connectors_draw_type_c_results(ycs_type_c_scan_t *scan);
void ycs_connectors_draw_lightning_results(const ycs_lightning_scan_t *scan);
/* Keep the last measured values available when a probe is lifted or a page redraws. */
void ycs_connectors_store_type_c(const ycs_type_c_scan_t *scan);
void ycs_connectors_store_lightning(const ycs_lightning_scan_t *scan);

#endif
