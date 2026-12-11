#ifndef YCS_BUTTONS_H
#define YCS_BUTTONS_H

#include <stdint.h>

typedef enum {
    YCS_BUTTON_NONE = 0,
    YCS_BUTTON_PA0_SHORT = 1,
    YCS_BUTTON_PA0_LONG = 2,
    YCS_BUTTON_PA1 = 3,
    YCS_BUTTON_PB0 = 4
} ycs_button_event_t;

void ycs_buttons_init(void);
ycs_button_event_t ycs_buttons_poll(void);

#endif
