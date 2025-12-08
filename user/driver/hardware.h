#ifndef __HARDWARE_H__
#define __HARDWARE_H__

/* Includes ------------------------------------------------------------------*/
#include "stm32f10x.h"
#include "stm32f10x_conf.h"
#include "stm32f10x_rcc.h"
#include "stm32f10x_usart.h"
#include "stm32f10x_gpio.h"
#include "misc.h"
#include "stdint.h"

/* Defines ------------------------------------------------------------------*/
#define UART_DEBUG  USART1
#define UART_ESP    USART2

/* Function prototypes ------------------------------------------------------*/
void HW_GpioInit(void);
void DebugUart_Init(void);
void ESP_UartInit(void);
void HW_NviConfig(void);
void delay_init(void);
void Delay_ms(uint32_t ms);
void SysTick_Handler(void);
uint32_t GetTick_ms(void);


#endif /* __HARDWARE_H__ */
