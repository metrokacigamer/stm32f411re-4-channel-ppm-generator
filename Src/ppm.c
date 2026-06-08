#include "ppm.h"

volatile uint16_t ppm_values[CHANNELS] = {1000, 1000, 1000, 1000};
volatile uint16_t channels[CHANNELS];
volatile uint8_t frame_ready = 0;
volatile uint8_t cc1_int = 0;
volatile uint32_t timer_values[5];

volatile uint32_t ccr_values[4];

#include "adc.h"
#define STM32F411xE

#include "stm32f4xx.h"
#include <stdio.h>

#define PULSE 300
#define FRAME 10000

#define TIM_CC1IE 					(1U<<2)
#define TIM_CC2IE 					(1U<<2)
#define TIM_CC3IF					(1U<<2)
#define TIM_CC2IF					(1U<<2)
#define TIM_CC1IF					(1U<<1)
#define CEN							(1U<<0)
#define GPIOAEN						(1U<<0)
#define TIM5EN						(1U << 3)
#define TIM2EN						(1U << 0)

#define OC2PE						(1U<<11)

#define AF1							(0x1U)
#define AF2							(0x2U)

#define CC1E						(1U << 0)

#define CC3E						(1U << 8)
#define CC1S_1 						(1U << 1)
#define CC1S_0 						(1U << 0)
volatile uint8_t ppm_index = 0;
volatile uint32_t frame_sum = 0;

void ppm_tx_init(void)
{
    RCC->APB1ENR |= TIM2EN;
    RCC->AHB1ENR |= GPIOAEN;

    TIM2->PSC = 15;
    TIM2->ARR = 0xFFFFFFFF;
    TIM2->CCMR1 = 0;

    TIM2->CCER  |= TIM_CCER_CC2E;

    // CH2 compare interrupt enable

    // enable CC2 channel (IMPORTANT)

    GPIOA->MODER &= ~(3U << 2 * 1);
    GPIOA->MODER |= (2U << 2 * 1);

    GPIOA->AFR[0] &= ~(0xFU << 4 * 1);
    GPIOA->AFR[0] |= (AF1 << 4 * 1);

    TIM2->CCMR1 &= ~(7U << 12);
    TIM2->CCMR1 |= 3U << 12;
    TIM2->DIER |= TIM_DIER_CC2IE;

    NVIC_EnableIRQ(TIM2_IRQn);


    TIM2->EGR = TIM_EGR_UG;

    TIM2->CCR2 = 1000;
    TIM2->CR1 |= TIM_CR1_CEN;
}

void ppm_rx_init(void)
{
	RCC->AHB1ENR |= GPIOAEN;
	RCC->APB1ENR |= TIM5EN;

	TIM5->PSC = 15;

	TIM5->ARR = 0xFFFFFFFF;

	//CC1S = 01, IC1 input = TI1
	TIM5->CCMR1 |= CC1S_0; //
	TIM5->CCMR1 &= ~CC1S_1; //
	TIM5->CCER &= ~(1U << 1 | 1U << 3);//CC1P | CC1NP

	TIM5->DIER |= TIM_DIER_CC1IE;
	//SMCR - input trigger on T1FP1
//	TIM2->SMCR &= ~(1U << 4 | 1U << 5 | 1U << 6);
//	TIM2->SMCR |= 1U<<4 | 1U<<6;
//	TIM2->SMCR &= ~(1U<<5);
//
//	TIM2->SMCR &= ~(1U << 2 | 1U << 1 | 1U << 0);
//	TIM2->SMCR |= 1U<<2;

	NVIC_EnableIRQ(TIM5_IRQn);

	//PA0 mode = AF. AFRL0 = AF1;
	GPIOA->MODER &= ~(3U << 0);
	GPIOA->MODER |= 2U << 0;

	GPIOA->AFR[0] &= ~(0xFU << 4 * 0);
	GPIOA->AFR[0] |= AF2 << 4 * 0;

	GPIOA->PUPDR |= (1U << 1) << 2 * 0;
	GPIOA->PUPDR &= ~((1U << 0) << 2 * 0);
	//Turn on CC1E
	TIM5->CCER |= CC1E;

    TIM5->EGR |= TIM_EGR_UG;
	TIM5->CR1 |= CEN;
}

#define SYNC 2800

volatile uint32_t last_capture = 0;
volatile uint8_t ch_index = 0;

void TIM5_IRQHandler(void)
{
	if(TIM5->SR & TIM_SR_CC1IF) //CH3
	{
//		timer_values[0] = TIM5->CNT;//for debugging
//		ccr_values[0] = TIM5->CCR1;//for debugging

		TIM5->SR &= ~TIM_SR_CC3IF;
		uint32_t now = TIM5->CCR1;
		uint32_t diff = now - last_capture;
		last_capture = now;

		if(diff < SYNC)
		{
			if(ch_index < CHANNELS)
			{

//				timer_values[1] = TIM5->CNT;//for debugging
//				ccr_values[1] = TIM5->CCR1;//for debugging

				channels[ch_index++] = diff;
			}
		}
		else
		{

//			timer_values[2] = TIM5->CNT;//for debugging
//			ccr_values[2] = TIM5->CCR1;//for debugging

			if(ch_index == CHANNELS)
			{
//				timer_values[3] = TIM5->CNT;//for debugging
//				ccr_values[3] = TIM5->CCR1;//for debugging
				frame_ready = 1;
			}
			ch_index = 0;
		}
	}
}

void ppm_set_values(void)
{
    ppm_values[0] = adc_to_ppm(adc_channel_read(8)); // Throttle
    ppm_values[1] = (ppm_values[0] - 1000)/2 + 1000; // Roll
    ppm_values[2] = (ppm_values[1] - 1000)/2 + 1000; // Pitch
    ppm_values[3] = (ppm_values[2] - 1000)/2 + 1000; // Yaw
}

uint16_t adc_to_ppm(uint16_t adc)
{
	return 1000 + ((uint32_t)adc * 800)/4095;
}

void TIM2_IRQHandler(void)
{
//	if (TIM2->SR & TIM_SR_CC1IF)
//	{
//		TIM2->SR &= ~TIM_SR_CC1IF;
////		if(cc1_int)
////		{
////			TIM2->CCR1 += channels[0];
////			cc1_int = 0;
////		}
////		else
////		{
////			TIM2->CCR1 += 4000 - channels[0];
////			cc1_int = 1;
////		}
//		cc1_int = 1;
//	}
	if(TIM2->SR & TIM_SR_CC2IF)
    {
//		frame_ready++; //for debugging
    	TIM2->SR &= ~TIM_SR_CC2IF;
    	static uint8_t state = 0;
        if (state == 0)
        {
//        	timer_values[0] = TIM5->CNT;//for debugging
//        	ccr_values[0] = TIM5->CCR2;//for debugging

//capture high time,
//set compare register to count + pulse, set state = 1;
			TIM2->CCR2 += PULSE;

//        	ccr_values[1] = TIM5->CCR2; //debugging
//        	timer_values[1] = TIM5->CNT; //debugging

			state = 1;
        }
        else
        {
        	//        	ccr_values[2] = TIM5->CCR2;//debug
//        	timer_values[2] = TIM5->CNT;//debug
			if(ppm_index < CHANNELS)
			{

				frame_sum += ppm_values[ppm_index];
				TIM2->CCR2 += ppm_values[ppm_index] - PULSE;
				ppm_index++;

//	        	ccr_values[3] = TIM5->CCR2;//debug
//	        	timer_values[3] = TIM5->CNT;//debug
			}
			else
			{
				TIM2->CCR2 += FRAME - frame_sum - PULSE;
				frame_sum = 0;
				ppm_index = 0;
				ppm_set_values();

//	        	ccr_values[4] = TIM5->CCR2;//debug
//	        	timer_values[4] = TIM5->CNT;//debug
			}
			state = 0;
        }
    }
}
