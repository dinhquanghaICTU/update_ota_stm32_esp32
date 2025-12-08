#ifndef __UART_H__
#define __UART_H__

#include "hardware.h"
#include <stddef.h>


void uart_init(void);
void DebugUart_Init(void);
void ESP_UartInit(void);
void uart_debug_sendbyte(uint8_t data);
void uart_debug_send_str(const char *str);

/* ESP UART receive functions */
uint16_t ESP_Uart_GetData(uint8_t *buf, uint16_t max_len);
uint16_t ESP_Uart_Available(void);

/* ESP UART send functions */
void ESP_Uart_SendByte(uint8_t data);
void ESP_Uart_SendStr(const char *str);

#endif //__UART_H__