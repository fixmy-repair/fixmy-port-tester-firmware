#ifndef YCS_POWER_H
#define YCS_POWER_H

/* PB1 holds board power on; PD2 drives the shutdown tone. */
void ycs_power_init(void);
void ycs_power_beep(void);
void ycs_power_off(void);

#endif
