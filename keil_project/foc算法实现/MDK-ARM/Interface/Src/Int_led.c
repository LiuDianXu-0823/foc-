#include "Int_led.h"

void led1_on()
{
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_0,GPIO_PIN_RESET);
}

void led1_off()
{
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_0,GPIO_PIN_SET);
}

void led1_control(uint8_t status)
{
	if(status)
	{
		led1_on();
	}
	else
	{
		led1_off();
	}
}

void led1_turn()
{
	HAL_GPIO_TogglePin(GPIOA,GPIO_PIN_0);

}

void led2_on()
{
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_1,GPIO_PIN_RESET);
}

void led2_off()
{
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_1,GPIO_PIN_SET);
}

void led2_control(uint8_t status)
{
	if(status)
	{
		led1_on();
	}
	else
	{
		led1_off();
	}
}

void led2_turn()
{
	HAL_GPIO_TogglePin(GPIOA,GPIO_PIN_1);
}

