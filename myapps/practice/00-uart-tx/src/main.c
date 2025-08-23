// Tx/Rx: PA09[PA11]/PA10[PA12]

//#include <string.h>
#include "stm32g0xx_hal_msp.h"

UART_HandleTypeDef huart1;

char buffer[] = "Hello World\r\n";
#define TXBUFFERSIZE  14    //strlen(buffer)
#define TIMEOUT 1000        //right val?

static void uart_init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  huart1.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart1.Init.ClockPrescaler = UART_PRESCALER_DIV1;
  huart1.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  while (HAL_UART_Init(&huart1) != HAL_OK);

}


int main(void)
{
  HAL_Init();
  SystemClock_Config();
  uart_init();
  
  while(1)
  {
    HAL_UART_Transmit(&huart1, (uint8_t *)buffer, TXBUFFERSIZE, TIMEOUT);
    HAL_Delay(100);
  }
}

