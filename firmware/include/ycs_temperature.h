#ifndef YCS_TEMPERATURE_H
#define YCS_TEMPERATURE_H

/* On-chip sensor setup at 0x16ABA and polling wrapper at 0x133E4. */
int ycs_temperature_init(void);
int ycs_temperature_read(float *celsius);

#endif
