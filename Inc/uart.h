#ifndef UART_H_
#define UART_H_
#include <stdio.h>
#define STM32F411xE

#include "stm32f4xx.h"

void uart2_tx_init(void);

char uart2_read();

void uart2_rxtx_init(void);

#endif /* UART_H_ */
