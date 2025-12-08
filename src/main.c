
/* Includes ------------------------------------------------------------------*/
#include "stm32f10x.h"
#include "stm32f10x_conf.h"
#include "hardware.h"
#include "uart.h"
#include "gsm_utilities.h"

int main(void)
{  
  char line[256];
  line_queue_t *esp_queue;
  
  uart_init();
  DebugUart_Init();
  ESP_UartInit();
  HW_NviConfig();
  delay_init();
  

  esp_queue = uart_get_line_queue(UART_ESP);
  if(esp_queue != NULL) {
    line_queue_init(esp_queue);
  }

  uart_debug_send_str("System started\r\n");

  while (1)
  {

    uart_line_process(UART_ESP);
    

    if(esp_queue != NULL && !line_queue_is_empty(esp_queue)) {
      if(line_queue_pop(esp_queue, line)) {
        uart_debug_send_str("ESP: ");
        uart_debug_send_str(line);
        uart_debug_send_str("\r\n");
      }
    }
    
    Delay_ms(10);  
  }
}

