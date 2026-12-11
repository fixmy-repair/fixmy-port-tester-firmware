#ifndef YCS_USB_BSP_H
#define YCS_USB_BSP_H

/* Board-specific hooks required by the HDSC 3.2.0 USB middleware. */
#include "usb_lib.h"
#include "hc32_ll_utility.h"

void usb_bsp_init(usb_core_instance *pdev, stc_usb_port_identify *port);
void usb_bsp_nvicconfig(usb_core_instance *pdev);
void usb_udelay(uint32_t usec);
void usb_mdelay(uint32_t msec);

#endif
