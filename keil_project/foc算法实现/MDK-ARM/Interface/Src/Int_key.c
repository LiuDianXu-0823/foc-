#include "Int_key.h"
KEY key[KEY_NUM];

void key_10ms_scan()
{
	key[0].key_status=HAL_GPIO_ReadPin(GPIOF,GPIO_PIN_8);
	key[1].key_status=HAL_GPIO_ReadPin(GPIOF,GPIO_PIN_9);
	key[2].key_status=!(HAL_GPIO_ReadPin(GPIOF,GPIO_PIN_10));
	key[3].key_status=!(HAL_GPIO_ReadPin(GPIOF,GPIO_PIN_11));
	for(int i=0;i<KEY_NUM;i++)
	{
		switch(key[i].key_judge)
		{
			case 0:
				if(key[i].key_status==0)
					 key[i].key_judge = 1;
				break;
			case 1:
				if(key[i].key_status==0)
				{
					key[i].key_return=1;
					key[i].key_judge = 2;
				} 
				else
					key[i].key_judge = 0;
				break;
			case 2:
				if(key[i].key_status==1)
				{
					key[i].key_judge = 0;
				}
				break;
		}
	}
}

uint8_t key_scan()
{
	if(key[0].key_return == 1)
	{
		key[0].key_return=0;
		return 1;
	}
	if(key[1].key_return == 1)
	{
		key[1].key_return=0;
		return 2;
	}
	if(key[2].key_return == 1)
	{
		key[2].key_return=0;
		return 3;
	}
	if(key[3].key_return == 1)
	{
		key[3].key_return=0;
		return 4;
	}
	return 0;
}





