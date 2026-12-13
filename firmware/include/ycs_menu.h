#ifndef YCS_MENU_H
#define YCS_MENU_H

#include <stdint.h>
#include "ycs_buttons.h"
#include "ycs_connector_scan.h"

/* RAM-only menu reconstruction from the recovered state table and user photos. */
void ycs_menu_init(void);
void ycs_menu_draw_splash(void);
void ycs_menu_draw(void);
/* The original About page draws the ID 0 value reread after startup sync. */
void ycs_menu_set_display_version(const char version[8]);
void ycs_menu_handle(ycs_button_event_t event);
/* The original connector renderers select page state 1 or 2 before drawing. */
void ycs_menu_select_connector(ycs_connector_kind_t kind);
uint8_t ycs_menu_monitor_active(void);
uint8_t ycs_menu_usb_monitor_active(void);
uint8_t ycs_menu_hdmi_active(void);
uint8_t ycs_menu_monitor_exit_blocked(ycs_button_event_t event,
                                      float bus_volts);
/* Original state index for the connector detector: 1/2 when active, 3 otherwise. */
uint8_t ycs_menu_connector_state(void);
uint8_t ycs_menu_shutdown_minutes(void);
uint8_t ycs_menu_home_active(void);
uint8_t ycs_menu_chinese(void);
/* A confirmed Settings action is consumed by the main loop's boot gate. */
uint8_t ycs_menu_take_update_request(void);
void ycs_menu_update_failed(void);

#endif
