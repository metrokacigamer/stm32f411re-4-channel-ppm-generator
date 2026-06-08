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
//		if(cc1_int = 1)
//		{
//			cc1_int = 0;
//			if(active)
//			{
////				printf("from cc1\n\r");
//				tim3_pwm_duty_set(channels[0], 1000, 1800, 1000, 2000);
//				active = 0;
//			}
//			else
//			{
//				tim3_pwm_duty_set(2800 - channels[0], 1000, 1800, 2000, 3000);
//				active = 1;
//			}
//		}

		if(frame_ready)
		{
			frame_ready = 0;
//			printf("frame_count=%u CNT0=%lu, CNT1=%lu, CNT2=%lu, CNT3=%lu\r\n",
//				   frame_ready,
//				   timer_values[0],timer_values[1],timer_values[2],timer_values[3]);
//
//
//			printf("CCRV0=%lu, CCRV1=%lu, CCRV2=%lu, CCRV3=%lu\r\n",
//				   ccr_values[0],ccr_values[1],ccr_values[2],ccr_values[3]);
//			printf("CNT=%lu CCR2=%lu SR=%04lx DIER=%04lx CR1=%04lx PSC = %lu\r\n",
//						   TIM2->CNT,
//						   TIM2->CCR2,
//						   TIM2->SR,
//						   TIM2->DIER,
//						   TIM2->CR1,
//						   TIM2->PSC);
//			systickDelayMs(1000);
			tim3_gpioc6_pwm_duty_set(channels[0], 1000, 1800, 50, 3800);
			tim3_gpioc7_pwm_duty_set(channels[1], 1000, 1800, 50, 3800);
			tim3_gpioc8_pwm_duty_set(channels[2], 1000, 1800, 50, 3800);
			tim3_gpioc9_pwm_duty_set(channels[3], 1000, 1800, 50, 3800);
			printf("ch 1 - %lu, ch2 - %lu, ch3 - %lu, ch4 - %lu \n\r", channels[0], channels[1], channels[2], channels[3]);

		}
//		printf("TIM 2 CNT=%lu CCR2=%lu CCR1=%lu SR=%04lx DIER=%04lx CR1=%04lx PSC = %lu\r\n",
//		       TIM2->CNT,
//		       TIM2->CCR2,
//		       TIM2->CCR1,
//		       TIM2->SR,
//		       TIM2->DIER,
//		       TIM2->CR1,
//			   TIM2->PSC);
//
//		printf("TIM 5 CNT=%lu CCR2=%lu SR=%04lx DIER=%04lx CR1=%04lx PSC = %lu\r\n",
//		       TIM5->CNT,
//		       TIM5->CCR1,
//		       TIM5->SR,
//		       TIM5->DIER,
//		       TIM5->CR1,
//			   TIM5->PSC);
//
		printf("ppm 1 - %lu, ppm 2 - %lu, ppm 3 - %lu, ppm 4 - %lu\n\r", ppm_values[0], ppm_values[1], ppm_values[2], ppm_values[3]);



	//	send PPM
//		while(!frame_ready) {}//WAIT UNTIL PPM RECEIVED
//		frame_ready = 0;
//
//		printf("ch 1 - %lu, ch2 - %lu, ch3 - %lu, ch4 - $lu \n\r", channels[0], channels[1], channels[2], channels[3]);

//		sensor_value = channels[0];
//		tim2_pwm_duty_set(sensor_value, 1000, 2000, 10, 3500);

		//sensor_value = sensor_value/4 + channels[1];

		//access channels[CHANNELS];

	}
//	led_init();
//	uart2_tx_init();
//	pb0_adc_init();
//
//	tim5_pwm_out_init(20000, 1500);
//
//	start_conversion();
//
//	tim2_pwm_in_init();
//	//read ADC
//	//Convert ADC to 12-bit PWM(PAx -- PAx.MODER = AF. PA.AFR[0] = PAx.AF1))
//	//Read PWM from another input/AF pin
//	//transform PWM 1 sec period blink time for LED, minimum active duty 50ms, max - 5000.
//	while(1)
//	{
//		//read this every 5 cycles
//		if(iteration%5 == 0)
//		{
//			sensor_value = adc_read();
//		}
//		iteration++;
//
//		printf("sensor: %d \n\r",(int) sensor_value);
//		high_time = sensor_value * 1000 * 1.0/1024;
//		tim5_pwm_duty_set(high_time + 10 < 4000 ? high_time + 20 : 3999, 0 , 4000, 500, 2500);
//		high_time = tim5_cnt_val();
//		printf("pwm compare value pwm_out: %d \n\r",(int) high_time);

//		high_ticks = high_tick_read();
//		period_ticks = period_tick_read();
//
//		printf("pwm HIGH value pwm_in: %d \n\r",(int) high_ticks);
//
//		//systick delayms for high/period * 1000;
//		turn_off_led();
////
//		toggle_led();
//		systickDelayMs((int)(high_ticks * 1.0/period_ticks * 100));
//		toggle_led();
////
//		systickDelayMs((int)((1-high_ticks * 1.0/period_ticks) * 100));
//	}

}
