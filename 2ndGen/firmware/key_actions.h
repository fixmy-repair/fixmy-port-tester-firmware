#ifndef GEN2_KEY_ACTIONS_H
#define GEN2_KEY_ACTIONS_H

#include <stdint.h>

/* The first six bytes correspond to the stock task-5 state and request bytes
 * at 0x1FFF84B8. Page/mode are requests for the future display/scan driver. */
typedef struct {
    uint8_t task[6];
    uint8_t page_request;
    uint8_t scan_mode_request;
} Gen2KeyActions;

enum {
    GEN2_NO_REQUEST = 0xffu,
    GEN2_PAGE_TESTING = 2u,
    GEN2_SCAN_LIGHTNING = 0u,
    GEN2_SCAN_TYPEC = 1u
};

void gen2_key_actions_init(Gen2KeyActions *actions);
/* Key 0/1/2 correspond to PA0/PA1/PB0. Event codes are from keys.c.
 * The stock callbacks ignore event 3. */
void gen2_key_action(Gen2KeyActions *actions, unsigned key,
                     uint8_t event);

#endif
