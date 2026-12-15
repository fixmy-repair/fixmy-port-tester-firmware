#ifndef GEN2_LCD_HARDWARE_H
#define GEN2_LCD_HARDWARE_H

#include "lcd_spi_startup.h"
#include "lcd_transport.h"
#include "scan_gpio.h"
#include <stdint.h>

typedef struct {
    Gen2LcdSpiStartupBus spi;
    ScanGpioBus gpio;
    Gen2LcdTransport transport;
    uint32_t core_clock_hz;
    uint32_t poll_limit;
} Gen2LcdHardware;

/* Combines the recovered SPI3, PB/PF display pins, reset sequence, and LCD
 * command stream. The caller must configure the clock tree first. */
int gen2_lcd_hardware_initialize(Gen2LcdHardware *hardware,
                                 uint8_t rotation);
Gen2LcdHardware gen2_lcd_hardware_direct(uint32_t core_clock_hz,
                                         uint32_t poll_limit);

#endif
