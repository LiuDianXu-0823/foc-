#ifndef __INT_UART_H
#define __INT_UART_H
#include "stm32f1xx_hal.h"
#include "usart.h"
#include "stdio.h"
#include "stdlib.h"
#include "string.h"

#define UART_MAX_BUFF 512
#define UART_MAX_TIME 100

extern uint8_t int_uart_index;
extern uint8_t int_uart_buff[UART_MAX_BUFF];

void uart_proc(void);



#endif