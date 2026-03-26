/*
 * uart.c
 *
 *  Created on: 2026. 3. 23.
 *      Author: hackq
 */

#include "uart.h"

#define UART_BUFFER_MAX		0x100

extern UART_HandleTypeDef huart1;

static uint16_t q_head = 0;
static uint16_t q_tail = 0;
static uint8_t q_buf[UART_BUFFER_MAX];
static uint8_t q_data;

bool uartInit(void)
{
	HAL_UART_Receive_IT(&huart1, &q_data, 1);
	return true;
}

uint32_t uartWrite(uint8_t ch, uint8_t *p_data, uint32_t length)
{
	uint32_t ret = 0;
	HAL_StatusTypeDef hal_ret;

	switch(ch)
	{
	case _DEF_CH1:
		hal_ret = HAL_UART_Transmit(&huart1, p_data, length, 100);
		if (hal_ret == HAL_OK) {
			ret = length;
		}
		break;
	}
	return ret;
}

uint32_t uartAvailable(uint8_t ch)
{
	uint32_t ret = 0;
	switch(ch)
	{
	case _DEF_CH1:
		ret = ((UART_BUFFER_MAX + q_tail) - q_head) & (UART_BUFFER_MAX - 1);
		break;
	}
	return ret;
}

uint8_t uartRead(uint8_t ch)
{
	uint8_t ret = 0;
	switch(ch)
	{
	case _DEF_CH1:
		if (q_head != q_tail) {
			ret = q_buf[q_head];
			q_head++;
			q_head = q_head & (UART_BUFFER_MAX - 1);
			break;
		}
	}
	return ret;
}

uint32_t uartPrintf(uint8_t ch, const char *fmt, ...)
{
	uint32_t ret = 0;
	va_list arg;
	char print_buf[256];

	va_start(arg, fmt);

	int len;
	len = vsnprintf(print_buf, 256, fmt, arg);
	va_end(arg);

	if (len > 0) {
		ret = uartWrite(ch, (uint8_t *)print_buf, length);
	}
	return ret;
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef * huart)
{
	if (&huart1 == huart) {
		uint16_t q_in_next;
		q_in_next = (q_head + 1) & (UART_BUFFER_MAX - 1);
		if (q_in_next != q_tail) {
			q_buf[q_in] = q_data;
			q_in = q_in_next;
		}
		HAL_UART_Receive_IT(huart, &q_data, 1);
	}
}
