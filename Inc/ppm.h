#ifndef PPM_H_
#define PPM_H_

#include <stdint.h>

#define CHANNELS 4

extern volatile uint16_t ppm_values[CHANNELS];
extern volatile uint16_t channels[CHANNELS];
extern volatile uint8_t frame_ready;
extern volatile uint32_t timer_values[5];
extern volatile uint32_t ccr_values[4];

extern volatile uint8_t cc1_int;

uint16_t adc_to_ppm(uint16_t adc);
void ppm_tx_init(void);
void ppm_rx_init(void);
void ppm_set_values(void);

#endif
