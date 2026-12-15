#ifndef GEN2_HDMI_PAGE_H
#define GEN2_HDMI_PAGE_H

#include "lcd_transport.h"
#include "scan_model.h"
#include <stdint.h>

typedef int (*Gen2HdmiFill)(uint16_t x, uint16_t y,
                             uint16_t width, uint16_t height,
                             uint16_t color, void *context);
typedef int (*Gen2HdmiText)(uint16_t x, uint16_t y, const char *text,
                             uint8_t height, uint16_t foreground,
                             uint16_t background, void *context);

typedef struct {
    Gen2HdmiFill fill;
    Gen2HdmiText text;
    void *context;
} Gen2HdmiPainter;

/* Until the breakout is measured, S01-S20 are tester scan channels, not
 * physical HDMI pin numbers. The raw view shows each saved five-sample
 * average even when Type-C rules classify its state as OL or GND. */
int gen2_hdmi_page_plan(const Gen2HdmiPainter *painter,
                        const ScanTypeCState *scan, uint8_t raw);

int gen2_hdmi_page_draw(const Gen2LcdTransport *transport,
                        const ScanTypeCState *scan, uint8_t raw,
                        uint8_t rotation, uint32_t poll_limit);

/* Connector-oriented HDMI page. Pins 9 and 10 are explicitly unresolved;
 * the other pin assignments are user-reported and await a live scan check.
 * The existing S01-S20 page remains available for
 * checking the underlying scan data during hardware validation. */
int gen2_hdmi_pin_page_plan(const Gen2HdmiPainter *painter,
                            const ScanTypeCState *scan);
int gen2_hdmi_pin_page_draw(const Gen2LcdTransport *transport,
                            const ScanTypeCState *scan,
                            uint8_t rotation, uint32_t poll_limit);

#endif
