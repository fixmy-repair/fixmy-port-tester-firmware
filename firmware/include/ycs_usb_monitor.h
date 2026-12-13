#ifndef YCS_USB_MONITOR_H
#define YCS_USB_MONITOR_H

#include <stdint.h>

/* DC observations only. This hardware does not decode USB or USB-PD packets. */
void ycs_usb_monitor_draw_base(void);
void ycs_usb_monitor_store_sample(float bus_volts, float current_amps,
                                  float power_watts, uint16_t d_plus,
                                  uint16_t d_minus, uint16_t cc1,
                                  uint16_t cc2);
void ycs_usb_monitor_draw_sample(void);

#endif
