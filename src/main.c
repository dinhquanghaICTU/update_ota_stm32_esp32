
/* Includes ------------------------------------------------------------------*/
#include "stm32f10x.h"
#include "stm32f10x_conf.h"
#include "hardware.h"
#include "uart.h"
#include "gsm_utilities.h"
#include "gsm_data_layer.h"
#include "gsm_ota.h"

int main(void)
{  
  line_queue_t *esp_queue;
  gsm_data_layer_t gsm_context;
  uart_init();
  DebugUart_Init();
  ESP_UartInit();
  HW_NviConfig();
  delay_init();
  

  esp_queue = uart_get_line_queue(UART_ESP);
  if(esp_queue != NULL) {
    line_queue_init(esp_queue);
  }

  
  gsm_data_layer_init(&gsm_context);
  gsm_ota_init(&gsm_ota_context);

  uart_debug_send_str("System started\r\n");

  while (1)
  {
    uart_line_process(UART_ESP);
  

    gsm_change_state(&gsm_context);
    
    gsm_ota_process(&gsm_ota_context);
    
    Delay_ms(10);  
  }
}

