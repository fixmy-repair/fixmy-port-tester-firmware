#ifndef GEN2_SUMMARY_PAGE_H
#define GEN2_SUMMARY_PAGE_H

#include <stdint.h>
#include "lcd_transport.h"
#include "scan_model.h"

enum {
    GEN2_SUMMARY_READY = 0u,
    GEN2_SUMMARY_TYPEC = 1u,
    GEN2_SUMMARY_LIGHTNING = 2u
};

typedef struct {
    int (*fill)(uint16_t x, uint16_t y, uint16_t width,
                uint16_t height, uint16_t color, void *context);
    int (*text)(uint16_t x, uint16_t y, const char *value,
                uint8_t height, uint16_t foreground,
                uint16_t background, void *context);
    void *context;
} Gen2SummaryPainter;

/* Page 1 of the stock UI is a result summary. States 0 and 2 count as
 * normal; 1 and 3 count as abnormal. Mode zero shows the initial ready page. */
int gen2_summary_page_plan(const Gen2SummaryPainter *painter,
                           const ScanTypeCState *typec,
                           const ScanLightningState *lightning,
                           uint8_t mode);
int gen2_summary_page_draw(const Gen2LcdTransport *transport,
                           const ScanTypeCState *typec,
                           const ScanLightningState *lightning,
                           uint8_t mode, uint8_t rotation,
                           uint32_t poll_limit);

#endif
