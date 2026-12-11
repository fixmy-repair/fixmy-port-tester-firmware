#ifndef YCS_ADC_H
#define YCS_ADC_H

#include <stdint.h>

/* ADC1 setup phases recovered from the application image. */
void ycs_adc_init_main_inputs(void);
void ycs_adc_init_channel5(void);
void ycs_adc_enable_averaging(void);
void ycs_adc_init_detection_inputs(uint8_t state_byte);

/* Reads a channel as in image 0x130BC; zero also denotes a timeout. */
uint16_t ycs_adc_read(uint8_t channel);
/* Return 1 only when conversion completed, leaving *value valid. */
uint8_t ycs_adc_try_read(uint8_t channel, uint16_t *value);
/* Original Supply Monitor scale: raw * 3.3 / 4096 volts. */
uint16_t ycs_adc_centivolts(uint16_t raw);

#endif
