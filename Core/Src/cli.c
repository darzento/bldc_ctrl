/*
 * cli.c
 *
 *  Created on: 2026. 2. 25.
 *      Author: hackq
 */
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include <stdint.h>
#include "main.h"
#include "uart.h"

static UART_HandleTypeDef* s_huart = NULL;

#define LOG_BUFFER_SIZE 128

static char debug_log_buf[LOG_BUFFER_SIZE];

void cli_init(void)
{
	MX_USART1_UART_Init(s_huart);
}

void cli_LOG(const char *fmt, ...) {
    va_list ap;

    va_start(ap, fmt);
    vsnprintf(debug_log_buf, LOG_BUFFER_SIZE, fmt, ap);
    va_end(ap);

    printf("%s", debug_log_buf);

    return ;
}
