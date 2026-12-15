/* Stock task-5 state dispatch at 0xFD68, excluding the separate automatic
 * insertion handler at 0x1096C and hardware-facing buzzer/display calls. */
#include "test_flow.h"

static void start_requested(Gen2KeyActions *actions, Gen2FlowOutput *output)
{
    if (actions->task[2] != 0u) {
        actions->task[0] = GEN2_FLOW_LIGHTNING_TEST;
        actions->task[2] = 0u;
        output->start_lightning = 1u;
    }
    if (actions->task[1] != 0u) {
        actions->task[0] = GEN2_FLOW_TYPEC_TEST;
        actions->task[1] = 0u;
        output->start_typec = 1u;
    }
}

void gen2_test_flow_poll(Gen2KeyActions *actions,
                         uint8_t lightning_active, uint8_t typec_active,
                         uint8_t summary_visible, Gen2FlowOutput *output)
{
    if (actions == 0 || output == 0)
        return;
    output->start_lightning = 0u;
    output->start_typec = 0u;
    output->page_request = GEN2_NO_REQUEST;
    output->scan_mode_request = GEN2_NO_REQUEST;
    output->shutdown_request = 0u;
    switch (actions->task[0]) {
    case GEN2_FLOW_IDLE:
        start_requested(actions, output);
        break;
    case GEN2_FLOW_LIGHTNING_TEST:
        if (lightning_active == 0u) {
            actions->task[0] = GEN2_FLOW_LIGHTNING_RESULT;
            output->page_request = GEN2_PAGE_LIGHTNING_RESULT;
            output->scan_mode_request = GEN2_SCAN_LIGHTNING;
        }
        break;
    case GEN2_FLOW_TYPEC_TEST:
        if (typec_active == 0u) {
            actions->task[0] = GEN2_FLOW_TYPEC_RESULT;
            output->page_request = GEN2_PAGE_TYPEC_RESULT;
            output->scan_mode_request = GEN2_SCAN_TYPEC;
        }
        break;
    case GEN2_FLOW_LIGHTNING_RESULT:
        start_requested(actions, output);
        if (actions->task[4] != 0u) {
            output->page_request = summary_visible != 0u ?
                GEN2_PAGE_LIGHTNING_RESULT : GEN2_PAGE_SUMMARY;
            actions->task[4] = 0u;
        }
        break;
    case GEN2_FLOW_TYPEC_RESULT:
        start_requested(actions, output);
        if (actions->task[3] != 0u) {
            output->page_request = summary_visible != 0u ?
                GEN2_PAGE_TYPEC_RESULT : GEN2_PAGE_SUMMARY;
            actions->task[3] = 0u;
        }
        break;
    default:
        break;
    }
    if (actions->task[5] != 0u)
        output->shutdown_request = 1u;
}
