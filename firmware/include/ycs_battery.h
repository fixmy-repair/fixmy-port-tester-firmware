#ifndef YCS_BATTERY_H
#define YCS_BATTERY_H

#include <stdint.h>

#define YCS_BATTERY_WARN     0x01U
#define YCS_BATTERY_CRITICAL 0x02U

/* Draw the battery meter at x=160..197, y=5..19 (image 0x18958). */
void ycs_battery_draw(void);
/* One ADC5 conversion drives both the meter and its safety decision. */
uint8_t ycs_battery_refresh(uint8_t home_active, uint8_t draw);
void ycs_battery_draw_warning(uint8_t chinese);

#endif
