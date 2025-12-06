#ifndef __UART_H__
#define __UART_H__

#include "hardware.h"
#include <stddef.h>


void uart_init(void);
void DebugUart_Init(void);
void ESP_UartInit(void);
void uart_debug_sendbyte(uint8_t data);
void uart_debug_send_str(const char *str);

#endif //__UART_H__