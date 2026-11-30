#ifndef __INT_LED_H__
#define __INT_LED_H__

#include "stm32f1xx_hal.h"


void led1_on(void);
void led1_off(void);
void led1_control(uint8_t status);
void led1_turn(void);

void led2_on(void);
void led2_off(void);
void led2_control(uint8_t status);
void led2_turn(void);

#endif

