/*
 * uart.c
 *
 *  Created on: 2026. 2. 25.
 *      Author: hackq
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "main.h"
#include "uart.h"

#define RX_BUFFER_SIZE 128

uint8_t rx_buffer[RX_BUFFER_SIZE]; // DMA가 데이터를 직접 꽂아넣을 메모리 공간

// 2. 메인루프와 인터럽트가 공유하는 깃발(Flag) 변수
// (최적화 방지를 위해 반드시 volatile을 붙여야 합니다!)
volatile uint8_t cmd_flag = 0;           // 1이 되면 명령어가 들어왔다는 뜻
volatile uint16_t cmd_len = 0;           // 들어온 명령어의 길이
static UART_HandleTypeDef* s_huart = NULL;

int _write(int file, char *ptr, int len) {
	HAL_UART_Transmit(s_huart, (uint8_t *)ptr, len, HAL_MAX_DELAY);
	return len;
}

void MX_USART1_UART_Init(UART_HandleTypeDef* huart)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */
  if (huart == NULL) {
	  huart = (UART_HandleTypeDef*)malloc(sizeof(UART_HandleTypeDef));
  /* USER CODE END USART1_Init 1 */
	  huart->Instance = USART1;
	  huart->Init.BaudRate = 38400;
	  huart->Init.WordLength = UART_WORDLENGTH_8B;
	  huart->Init.StopBits = UART_STOPBITS_1;
	  huart->Init.Parity = UART_PARITY_NONE;
	  huart->Init.Mode = UART_MODE_TX_RX;
	  huart->Init.HwFlowCtl = UART_HWCONTROL_NONE;
	  huart->Init.OverSampling = UART_OVERSAMPLING_16;
	  huart->Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
	  huart->AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
	  if (HAL_UART_Init(huart) != HAL_OK)
	  {
		Error_Handler();
	  }
	  s_huart = huart;
  /* USER CODE BEGIN USART1_Init 2 */
  }
  /* USER CODE END USART1_Init 2 */
}

bool uart_get_rx(uint8_t *data, uint16_t *len)
{
	if (cmd_flag == 0) {
		return false;
	}
	memcpy(data, rx_buffer, cmd_len);
	*len = cmd_len;
	cmd_flag = 0;
	return true;
}

/**
* @brief UART MSP Initialization
* This function configures the hardware resources used in this example
* @param huart: UART handle pointer
* @retval None
*/
void HAL_UART_MspInit(UART_HandleTypeDef* huart)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if(huart->Instance==USART1)
  {
  /* USER CODE BEGIN USART1_MspInit 0 */

  /* USER CODE END USART1_MspInit 0 */
    /* Peripheral clock enable */
    __HAL_RCC_USART1_CLK_ENABLE();

    __HAL_RCC_GPIOB_CLK_ENABLE();
    /**USART1 GPIO Configuration
    PB6     ------> USART1_TX
    PB7     ------> USART1_RX
    */
    GPIO_InitStruct.Pin = GPIO_PIN_6|GPIO_PIN_7;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF0_USART1;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* USER CODE BEGIN USART1_MspInit 1 */

  /* USER CODE END USART1_MspInit 1 */
  }

}

/**
* @brief UART MSP De-Initialization
* This function freeze the hardware resources used in this example
* @param huart: UART handle pointer
* @retval None
*/
void HAL_UART_MspDeInit(UART_HandleTypeDef* huart)
{
  if(huart->Instance==USART1)
  {
  /* USER CODE BEGIN USART1_MspDeInit 0 */

  /* USER CODE END USART1_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_USART1_CLK_DISABLE();

    /**USART1 GPIO Configuration
    PB6     ------> USART1_TX
    PB7     ------> USART1_RX
    */
    HAL_GPIO_DeInit(GPIOB, GPIO_PIN_6|GPIO_PIN_7);

  /* USER CODE BEGIN USART1_MspDeInit 1 */

  /* USER CODE END USART1_MspDeInit 1 */
  }
}

void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
    if (huart->Instance == USART1)
    {
    	// 1. 받은 데이터를 메인루프 전용 버퍼로 빠르게 '복사' (memcpy는 매우 빠름)
		rx_buffer[Size] = '\0'; // 문자열 끝 처리

		// 2. 메인 루프에 깃발을 올림
		cmd_len = Size;
		cmd_flag = 1;

        // 3. 처리가 끝났으니 다음 명령어를 받기 위해 DMA 수신을 다시 시작합니다.
        // (Normal 모드일 경우 반드시 다시 호출해줘야 합니다)
        HAL_UARTEx_ReceiveToIdle_DMA(huart, rx_buffer, RX_BUFFER_SIZE);
    }
}
