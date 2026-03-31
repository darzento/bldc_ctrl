/*
 * adc.c
 *
 *  Created on: 2026. 3. 31.
 *      Author: hackq
 */
#include "adc.h"

extern ADC_HandleTypeDef hadc;

uint32_t p_data[_DEF_MAX] = {0, };

bool adcInit(void)
{
	HAL_ADC_Start_DMA(&hadc, p_data, _DEF_MAX);
	return true;
}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* inHadc)
{
	if (inHadc->Instance == ADC1) {

	}
}



