
/* Includes ------------------------------------------------------------------*/
#include "stm32f10x.h"
#include "stm32f10x_conf.h"
#include "hardware.h"
#include "uart.h"

int main(void)
{
  uart_init();
  DebugUart_Init();

  while (1)
  {
    uart_debug_send_str("dinh quang ha test \r\n");
    Delay_ms(100);
  }
}

