#include "uart.h"
#include "ringbuff.h"

ringbuff_t esp_rx_buffer;
static uint8_t esp_rx_buffer_data[512];

void uart_init(void){
    
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    /*config gpio pa9-tx ; pa10-rx config for debug*/
    GPIO_InitTypeDef gpio_tx_debug;
    gpio_tx_debug.GPIO_Pin=GPIO_Pin_9 ;
    gpio_tx_debug.GPIO_Mode = GPIO_Mode_AF_PP;
    gpio_tx_debug.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &gpio_tx_debug);

    GPIO_InitTypeDef gpio_rx_debug;
    gpio_rx_debug.GPIO_Pin =GPIO_Pin_10;
    gpio_rx_debug.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    gpio_rx_debug.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &gpio_rx_debug);

    /*config gpio pa2-tx ; pa3_rx config for uart esp 32*/ 
    GPIO_InitTypeDef gpio_tx_esp;
    gpio_tx_esp.GPIO_Pin = GPIO_Pin_2;
    gpio_tx_esp.GPIO_Mode= GPIO_Mode_AF_PP;
    gpio_tx_esp.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &gpio_tx_esp);

    GPIO_InitTypeDef gpio_rx_esp;
    gpio_rx_esp.GPIO_Pin = GPIO_Pin_3;
    gpio_rx_esp.GPIO_Mode= GPIO_Mode_IN_FLOATING;
    gpio_rx_esp.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &gpio_rx_esp);
}


void DebugUart_Init(void){
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);
    USART_InitTypeDef uart_debug;
    uart_debug.USART_BaudRate = 115200;
    uart_debug.USART_WordLength = USART_WordLength_8b;
    uart_debug.USART_HardwareFlowControl =USART_HardwareFlowControl_None;
    uart_debug.USART_StopBits = USART_StopBits_1;
    uart_debug.USART_Parity = USART_Parity_No;
    uart_debug.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
    USART_Init(UART_DEBUG,&uart_debug);
    USART_Cmd(UART_DEBUG, ENABLE);
    USART_ITConfig(UART_DEBUG,USART_IT_RXNE, ENABLE);
}

/*
    UART_ESP config
*/

void ESP_UartInit(void){
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);
    USART_InitTypeDef uart_esp;
    uart_esp.USART_BaudRate = 115200;
    uart_esp.USART_WordLength = USART_WordLength_8b;
    uart_esp.USART_HardwareFlowControl =USART_HardwareFlowControl_None;
    uart_esp.USART_StopBits = USART_StopBits_1;
    uart_esp.USART_Parity = USART_Parity_No;
    uart_esp.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
    USART_Init(UART_ESP, &uart_esp);
    USART_Cmd(UART_ESP, ENABLE);
    USART_ITConfig(UART_ESP,USART_IT_RXNE, ENABLE);
    
    /* Initialize ring buffer for ESP UART */
    ringbuff_init(&esp_rx_buffer, esp_rx_buffer_data, 512);
}

/*
    uart handle send byte
*/

void uart_debug_sendbyte(uint8_t data){
    while (USART_GetFlagStatus(UART_DEBUG, USART_FLAG_TXE) == RESET);
    USART_SendData(UART_DEBUG, data);
    while (USART_GetFlagStatus(UART_DEBUG, USART_FLAG_TC) == RESET);
}

/*
    uart handle send string
*/

void uart_debug_send_str(const char *str){
    if(str == NULL)
        return;

    while (*str != '\0'){
        uart_debug_sendbyte(*str);
        str++;
    }
}

/*
    Get data from ESP UART ring buffer
    Returns: number of bytes read
*/
uint16_t ESP_Uart_GetData(uint8_t *buf, uint16_t max_len) {
    if(buf == NULL || max_len == 0) {
        return 0;
    }
    return ringbuff_read(&esp_rx_buffer, buf, max_len);
}

/*
    Check if ESP UART has data available
    Returns: number of bytes available in buffer
*/
uint16_t ESP_Uart_Available(void) {
    return ringbuff_get_full(&esp_rx_buffer);
}

/*
    ESP UART send byte
*/
void ESP_Uart_SendByte(uint8_t data){
    while (USART_GetFlagStatus(UART_ESP, USART_FLAG_TXE) == RESET);
    USART_SendData(UART_ESP, data);
    while (USART_GetFlagStatus(UART_ESP, USART_FLAG_TC) == RESET);
}

/*
    ESP UART send string
*/
void ESP_Uart_SendStr(const char *str){
    if(str == NULL)
        return;

    while (*str != '\0'){
        ESP_Uart_SendByte(*str);
        str++;
    }
}

