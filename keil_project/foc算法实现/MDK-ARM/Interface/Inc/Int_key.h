#ifndef __INT_KEY_H
#define __INT_KEY_H

#include "stm32f1xx_hal.h"


#define KEY_NUM 4

typedef struct{
	uint8_t key_status;
	uint8_t key_judge;
	uint8_t key_return;
}KEY;

extern KEY key[];
void key_10ms_scan();
uint8_t key_scan();
#endif



