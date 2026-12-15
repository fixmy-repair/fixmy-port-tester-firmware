#ifndef GEN2_TEST_FLOW_H
#define GEN2_TEST_FLOW_H

#include <stdint.h>
#include "key_actions.h"

enum {
    GEN2_FLOW_IDLE = 0u,
    GEN2_FLOW_LIGHTNING_TEST = 1u,
    GEN2_FLOW_TYPEC_TEST = 2u,
    GEN2_FLOW_LIGHTNING_RESULT = 3u,
    GEN2_FLOW_TYPEC_RESULT = 4u,
    GEN2_PAGE_SUMMARY = 1u,
    GEN2_PAGE_TYPEC_RESULT = 3u,
    GEN2_PAGE_LIGHTNING_RESULT = 4u
};

typedef struct {
    uint8_t start_lightning;
    uint8_t start_typec;
    uint8_t page_request;
    uint8_t scan_mode_request;
    uint8_t shutdown_request;
} Gen2FlowOutput;

/* Stock task-5 actions for manual requests and scan completion. A separate
 * presence poll handles automatic insertion before this state machine runs.
 * active flags are the stock scan collection flags (1=still testing).
 * summary_visible is the stock page-state==1 check used by a long press. */
void gen2_test_flow_poll(Gen2KeyActions *actions,
                         uint8_t lightning_active, uint8_t typec_active,
                         uint8_t summary_visible, Gen2FlowOutput *output);

#endif
