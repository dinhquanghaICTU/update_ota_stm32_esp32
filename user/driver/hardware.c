#include "hardware.h"

uint32_t time_delay;
static uint32_t system_tick = 0;

/*
    config nvic for uart debug and esp

*/

void HW_NviConfig(void){
    //uart_esp
    NVIC_InitTypeDef NVIC_InitStructure;

    NVIC_InitStructure.NVIC_IRQChannel= USART1_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    //uart_debug
    NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
    NVIC_Init(&NVIC_InitStructure);
}

/*
    init delay
*/

void delay_init(void){
    SysTick_Config(SystemCoreClock / 1000);
}

/*
    delay handle 1ms real
*/

void Delay_ms(uint32_t ms) {
    time_delay = ms;
    while(time_delay != 0);
}

/*
    systick handle delay
*/

void SysTick_Handler(void) {
    if(time_delay != 0) {
        time_delay--;
    }
    system_tick++;
}

uint32_t GetTick_ms(void) {
    return system_tick;
}
