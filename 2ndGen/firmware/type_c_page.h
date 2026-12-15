#ifndef GEN2_TYPE_C_PAGE_H
#define GEN2_TYPE_C_PAGE_H

#include "lcd_transport.h"
#include "scan_model.h"
#include <stdint.h>

typedef int (*Gen2TypeCFill)(uint16_t x, uint16_t y,
                             uint16_t width, uint16_t height,
                             uint16_t color, void *context);
typedef int (*Gen2TypeCText)(uint16_t x, uint16_t y, const char *text,
                             uint8_t height, uint16_t foreground,
                             uint16_t background, void *context);

typedef struct {
    Gen2TypeCFill fill;
    Gen2TypeCText text;
    void *context;
} Gen2TypeCPainter;

/* The stock screen's result slots, labels, positions, and result colors.
 * The connector and status marks are drawn from primitives because their
 * stock RAM bitmap assets have not yet been recovered. */
int gen2_type_c_page_plan(const Gen2TypeCPainter *painter,
                          const ScanTypeCState *scan, uint8_t battery_level);

int gen2_type_c_page_draw(const Gen2LcdTransport *transport,
                          const ScanTypeCState *scan, uint8_t battery_level,
                          uint8_t rotation, uint32_t poll_limit);

#endif
