#include "Int_adc.h"


uint16_t filter_buff[FILTER_BUFF_MAX];
uint8_t filter_buff_index;
uint16_t sum = 0;

uint16_t adc_get_value(ADC_HandleTypeDef *adc)
{
	HAL_ADC_Start(adc);
	HAL_ADC_PollForConversion(adc,10);
	return HAL_ADC_GetValue(adc);
}


uint16_t adc_smoothing_filter(ADC_HandleTypeDef *adc)
{
	uint16_t adc_average = 0;
	uint16_t adc_value = 0;
	
	sum -= filter_buff[filter_buff_index];
	adc_value = adc_get_value(adc);
	filter_buff[filter_buff_index] = adc_value;
	sum += filter_buff[filter_buff_index];
	adc_average = sum / FILTER_BUFF_MAX;
	filter_buff_index ++ ;
	if(filter_buff_index >= FILTER_BUFF_MAX)
	{
		filter_buff_index = 0;
	}
	return adc_average;
}
