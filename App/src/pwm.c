/*
 * pwm.c
 *
 *  Created on: 2026. 3. 24.
 *      Author: hackq
 */

#include "pwm.h"

extern TIM_HandleTypeDef htim1;

bool pwmInit(void)
{
	HAL_TIM_PWM_Start(htim1, TIM_CHANNEL_1);
	HAL_TIM_PWM_Start(htim1, TIM_CHANNEL_2);
	HAL_TIM_PWM_Start(htim1, TIM_CHANNEL_3);
}

void pwmWrite(uint8_t ch, uint16_t duty)
{
	switch(ch) {
	case _DEF_CH1:
		htim1->Instance->CCR1 = duty;
		break;
	case _DEF_CH2:
		htim1->Instance->CCR2 = duty;
		break;
	case _DEF_CH3:
		htim1->Instance->CCR3 = duty;
		break;
	}
}

uint16_t pwmRead(uint8_t ch)
{
	uint16_t ret = 0;

	switch(ch) {
	case _DEF_CH1:
		ret = htim1->Instance->CCR1;
		break;
	case _DEF_CH2:
		ret = htim1->Instance->CCR2;
		break;
	case _DEF_CH3:
		ret = htim1->Instance->CCR3;
		break;
	}
	return ret;
}
