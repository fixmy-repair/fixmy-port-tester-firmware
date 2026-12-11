/* Offline USB linkage probe only. No application UI or measurement loop. */
#include "usb_dev_core.h"
#include "usb_dev_cdc_class.h"
#include "usb_dev_desc.h"
#include "usb_dev_user.h"
#include "ycs_command.h"
#include "ycs_clock.h"
#include "ycs_stream.h"
#include "ycs_usb_app.h"

extern usb_core_instance usb_dev;

void ycs_app_main(void)
{
    stc_usb_port_identify port = { .u8CoreID = USBFS_CORE_ID };
    ycs_stream_t parser = {0};
    ycs_frame_t request;
    uint8_t response[YCS_FRAME_HEADER_SIZE + YCS_INFO_PAYLOAD_SIZE];
    uint8_t byte;
    ycs_clock_init();
    usb_dev_init(&usb_dev, &port, &user_desc, &class_cdc_cbk, &user_cb);
    for (;;) {
        if (ycs_usb_take(&byte) && ycs_stream_feed(&parser, byte, &request) == 1) {
            size_t length = ycs_command_info_from_chip(&request, response,
                                                        sizeof(response));
            if (length != 0) {
                (void)ycs_usb_send(response, length);
            }
        }
    }
}
