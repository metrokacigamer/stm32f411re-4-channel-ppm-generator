#include "led.h"
#include <stdint.h>
#include "uart.h"
#include "adc.h"
#include "systick.h"
#include "tim2.h"
#include "pwm.h"
#include "ppm.h"


uint32_t sensor_value;
uint32_t tim2_value;

uint32_t period_ticks;
uint32_t high_ticks;
uint32_t frequency;
uint32_t high_time;

uint32_t last_count = 0;
uint8_t active = 0;

int iteration = 0;
int main(void)
{
	uart2_tx_init();
	pb0_adc_init();

	ppm_tx_init();
	ppm_rx_init();
	tim3_gpioc_4channel_pwm_out_init(4000, 2000);

	while(1)
	{
		if(frame_ready)
		{
			frame_ready = 0;

			tim3_gpioc6_pwm_duty_set(channels[0], 1000, 1800, 50, 3800);
			tim3_gpioc7_pwm_duty_set(channels[1], 1000, 1800, 50, 3800);
			tim3_gpioc8_pwm_duty_set(channels[2], 1000, 1800, 50, 3800);
			tim3_gpioc9_pwm_duty_set(channels[3], 1000, 1800, 50, 3800);
			printf("ch 1 - %lu, ch2 - %lu, ch3 - %lu, ch4 - %lu \n\r", channels[0], channels[1], channels[2], channels[3]);

		}

		printf("ppm 1 - %lu, ppm 2 - %lu, ppm 3 - %lu, ppm 4 - %lu\n\r", ppm_values[0], ppm_values[1], ppm_values[2], ppm_values[3]);
	}
}
