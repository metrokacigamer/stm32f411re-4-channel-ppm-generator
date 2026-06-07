#ifndef ADC_H_
#define ADC_H_

#include <stdint.h>

void pa1_adc_init(void);
void pc0_adc_init(void);
void pb0_adc_init(void);
void start_conversion(void);
uint32_t adc_read(void);
uint32_t adc_channel_read(uint32_t channel);

#endif
