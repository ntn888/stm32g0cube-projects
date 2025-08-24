// Tx/Rx: PA09[PA11]/PA10[PA12]

//#include <string.h>
//#include <stdio.h>
#include "stm32g0xx_hal_msp.h"

UART_HandleTypeDef huart1;

char buffer[] = "Hello World\r\n";
#define TXBUFFERSIZE  14    //strlen(buffer)
#define TIMEOUT 0xFFFF
/*
int __io_putchar(int ch)
{
  HAL_UART_Transmit(&huart1, (uint8_t *)&ch, 1, TIMEOUT);
  return ch;
}
*/
/*
setvbuf(stout, NULL, _IOLBF, 0);

int _write (int file, const void * ptr, size_t len)
{
  HAL_UART_Transmit(&huart1, ptr, len, TIMEOUT);
  return len;
}
*/
static void uart_init(void)
{

  huart1.Instance = USART1;   // Defined in CMSIS header as peripheral address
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
    //printf("Hello World\r\n");
    HAL_Delay(100);
  }
}

