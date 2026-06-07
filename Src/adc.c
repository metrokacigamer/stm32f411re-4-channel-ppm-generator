#define STM32F411xE

#include "stm32f4xx.h"
#include "adc.h"

#define ADC1EN 			(1U<<8)

#define GPIOAEN 		(1U<<0)

#define GPIOBEN 		(1U<<1)

#define GPIOCEN 		(1U<<2)

#define ADC_CH1 		(1U<<0)


#define ADC_CH10 		(1U<<3) | (1U<<2)

#define ADC_CH8 		(1U<<3)

#define ADC_SEQ_LEN_1 	0x00

#define CR2_ADON		(1U<<0)
#define CR2_CONT		(1U<<1)
#define CR2_SWSTART 	(1U<<30)

#define SR_EOC			(1U<<1)

void pa1_adc_init(void)
{
	RCC->APB2ENR |= ADC1EN;

	RCC->AHB1ENR |= GPIOAEN;
	GPIOA->MODER |= (1U<<2) | (1U<<3);//choose PC0 instead for ADC1_10 ch


	ADC1->SQR1 = ADC_SEQ_LEN_1;
	ADC1->SQR3 = ADC_CH1;

	ADC1->CR2 |= CR2_ADON;

//	//DEFAULT - 12 BIT MODE(00)
//	//10BIT MODE
//	ADC1->CR1 &= ~(1U<<25);
//	ADC1->CR1 |= (1U<<24);

//	//8BIT MODE
//	ADC1->CR1 |= (1U<<25);
//	ADC1->CR1 &= ~(1U<<24);
//	//6BIT MODE

//	ADC1->CR1 |= (1U<<25);
//	ADC1->CR1 |= (1U<<24);
}

void pb0_adc_init(void)
{
	RCC->APB2ENR |= ADC1EN;

	RCC->AHB1ENR |= GPIOBEN;
	GPIOB->MODER |= (1U<<1) | (1U<<0);//choose PB0 instead for ADC1_8 ch


	ADC1->SQR1 = ADC_SEQ_LEN_1;
	ADC1->SQR3 = ADC_CH8;

	ADC1->CR2 |= CR2_ADON;
}

uint32_t adc_channel_read(uint32_t channel)
{
	ADC1->SQR3 = channel;
	ADC1->CR2 |= CR2_SWSTART;

	while(!(ADC1->SR & SR_EOC)){}

	return ADC1->DR;
}

void start_conversion(void)
{
	ADC1->CR2 |= CR2_CONT;
	ADC1->CR2 |= CR2_SWSTART;
}

uint32_t adc_read(void)
{
	while(!(ADC1->SR & SR_EOC)){}

	return ADC1->DR;
}
