#ifndef __INT_ADC_H
#define __INT_ADC_H

#include "stm32f1xx_hal.h"
#include "adc.h"

#define FILTER_BUFF_MAX 10

uint16_t adc_get_value();
uint16_t adc_smoothing_filter();


#endif