
/* Includes ------------------------------------------------------------------*/
#include "stm32f10x.h"
#include "stm32f10x_conf.h"
#include "hardware.h"
#include "uart.h"
#include "gsm_utilities.h"
#include "gsm_data_layer.h"

int main(void)
{  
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

  // Khởi tạo state machine
  gsm_data_layer_init(&gsm_context);

  uart_debug_send_str("System started\r\n");

  while (1)
  {
    // Xử lý UART - đọc dữ liệu vào queue
    uart_line_process(UART_ESP);
    
    // Xử lý state machine - gửi lệnh và chờ phản hồi
    gsm_change_state(&gsm_context);
    
    Delay_ms(10);  
  }
}

