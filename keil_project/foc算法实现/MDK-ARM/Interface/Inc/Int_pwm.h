#ifndef __INT_PWM_H
#define __INT_PWM_H

#include "stm32f1xx_hal.h"
#include "tim.h"

#define TIM_CLK 72000000

extern uint32_t g_freq;
extern uint32_t g_duty;

void set_pwm_freq(TIM_HandleTypeDef *tim,uint16_t freq);
void set_pwm_duty(TIM_HandleTypeDef *tim,uint8_t duty);



#endif