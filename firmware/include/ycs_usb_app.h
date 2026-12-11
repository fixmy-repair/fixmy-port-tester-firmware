#ifndef YCS_USB_APP_H
#define YCS_USB_APP_H

#include <stddef.h>
#include <stdint.h>

/* CDC OUT bytes are queued by the USB interrupt. Returns 1 when read. */
int ycs_usb_take(uint8_t *byte);

/* Adds bytes to the vendor CDC IN ring. Returns bytes accepted. */
size_t ycs_usb_send(const uint8_t *data, size_t length);

#endif
