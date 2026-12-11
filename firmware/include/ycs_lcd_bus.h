#ifndef YCS_LCD_BUS_H
#define YCS_LCD_BUS_H

#include <stdint.h>

/* Reconstructs the SPI3 and disabled DMA1 channel setup at image 0x17378. */
int32_t ycs_lcd_bus_init(void);

#endif
