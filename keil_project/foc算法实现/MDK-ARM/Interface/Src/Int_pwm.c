#include "Int_pwm.h"

void set_pwm_freq(TIM_HandleTypeDef *tim,uint16_t freq)
{
	uint32_t prescaler;
	uint32_t current_arr = __HAL_TIM_GET_AUTORELOAD(&htim3);
	prescaler = (TIM_CLK / (freq * (current_arr + 1))) - 1;
	__HAL_TIM_SET_PRESCALER(tim, prescaler);	

}

void set_pwm_duty(TIM_HandleTypeDef *tim,uint8_t duty)
{
	__HAL_TIM_SET_COMPARE(tim, TIM_CHANNEL_1, duty);	
}
uint32_t counter1,counter2;
uint32_t g_freq;
uint32_t g_duty;

void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
    if(htim->Instance==TIM4)  //判断是哪个定时器触发
    {
        if(htim->Channel == HAL_TIM_ACTIVE_CHANNEL_1)  //判断是哪个通道触发
        {
            counter1=HAL_TIM_ReadCapturedValue(htim,TIM_CHANNEL_1)+1;//获取计数值+1
            g_freq=1000000/counter1;//计算频率
        }
		else if (htim->Channel == HAL_TIM_ACTIVE_CHANNEL_2)
		{
			counter1 = HAL_TIM_ReadCapturedValue(htim,TIM_CHANNEL_1)+1;
			counter2 = HAL_TIM_ReadCapturedValue(htim,TIM_CHANNEL_2)+1;
			g_duty = (counter2 * 100) / counter1; 
		}
    }
}