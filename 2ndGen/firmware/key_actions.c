/* Stock button callbacks at 0xEAE0, 0xEB78 and 0xEC20. */
#include "key_actions.h"

void gen2_key_actions_init(Gen2KeyActions *actions)
{
    if (actions == 0)
        return;
    for (unsigned i = 0; i < 6u; ++i)
        actions->task[i] = 0u;
    actions->page_request = GEN2_NO_REQUEST;
    actions->scan_mode_request = GEN2_NO_REQUEST;
}

void gen2_key_action(Gen2KeyActions *actions, unsigned key,
                     uint8_t event)
{
    if (actions == 0)
        return;
    switch (key) {
    case 0u:
        if (event == 2u)
            actions->task[5] = 1u;
        break;
    case 1u:
        if (event == 1u) {
            actions->task[1] = 1u;
            actions->scan_mode_request = GEN2_SCAN_TYPEC;
            actions->page_request = GEN2_PAGE_TESTING;
        } else if (event == 2u) {
            actions->task[3] = 1u;
        }
        break;
    case 2u:
        if (event == 1u) {
            actions->task[2] = 1u;
            actions->scan_mode_request = GEN2_SCAN_LIGHTNING;
            actions->page_request = GEN2_PAGE_TESTING;
        } else if (event == 2u) {
            actions->task[4] = 1u;
        }
        break;
    default:
        break;
    }
}
