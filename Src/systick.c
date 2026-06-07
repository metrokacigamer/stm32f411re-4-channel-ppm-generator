#define STM32F411xE

#include "stm32f4xx.h"
#include <stdint.h>

#define SYSTICK_LOAD_VAL		16000
#define CTRL_CLKSRC				(1U<<2)
#define CTRL_ENABLE 			(1U<<0)

#define CTRL_COUNTFLAG				(1U<<16)

void systickDelayMs(int n)
{
	SysTick->LOAD |= 16000;
	SysTick->VAL = 0;

	SysTick->CTRL |= CTRL_ENABLE;
	SysTick->CTRL |= CTRL_CLKSRC;

	for(int i=0; i < n; i++)
	{
		while(!(SysTick->CTRL & CTRL_COUNTFLAG)){}
	}

	SysTick->CTRL = 0;
}

uint32_t read_calib()
{
	return SysTick->CALIB;
}
