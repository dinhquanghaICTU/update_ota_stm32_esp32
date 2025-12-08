#include "gsm_utilities.h"
#include "ringbuff.h"
#include "uart.h"
#include "gsm_ota.h"
#include <string.h>

ringbuff_t esp_rx_buffer;

static line_queue_t esp_line_queue;


static char line_buffer[LINE_MAX_LENGTH];
static uint16_t line_index = 0;


void line_queue_init(line_queue_t *queue) {
    if(queue == NULL) return;
    
    queue->head = 0;
    queue->tail = 0;
    queue->count = 0;
    
    
    for(uint8_t i = 0; i < LINE_QUEUE_MAX_SIZE; i++) { 
        queue->lines[i][0] = '\0';
    }
}

uint8_t line_queue_is_empty(line_queue_t *queue) {
    if(queue == NULL) return 1;
    return (queue->count == 0);
}

uint8_t line_queue_is_full(line_queue_t *queue) {
    if(queue == NULL) return 1;
    return (queue->count >= LINE_QUEUE_MAX_SIZE);
}


uint8_t line_queue_get_count(line_queue_t *queue) {
    if(queue == NULL) return 0;
    return queue->count;
}


uint8_t line_queue_push(line_queue_t *queue, const char *line) {
    if(queue == NULL || line == NULL) return 0;
    
    if(line_queue_is_full(queue)) {
        return 0;
    }
    
    
    uint16_t len = strlen(line);
    if(len >= LINE_MAX_LENGTH) {
        len = LINE_MAX_LENGTH - 1;  
    }
    
    strncpy(queue->lines[queue->head], line, len);
    queue->lines[queue->head][len] = '\0';  
    
    queue->head = (queue->head + 1) % LINE_QUEUE_MAX_SIZE;
    queue->count++;
    
    return 1;
}


uint8_t line_queue_pop(line_queue_t *queue, char *line) {
    if(queue == NULL || line == NULL) return 0;
    
    if(line_queue_is_empty(queue)) {
        return 0;
    }
    
    
    strcpy(line, queue->lines[queue->tail]);
    
    
    queue->tail = (queue->tail + 1) % LINE_QUEUE_MAX_SIZE;
    queue->count--;
    
    return 1;
}


// uint8_t uart_parser_line(USART_TypeDef *uart, line_queue_t *line_queue) {
//     ringbuff_t *rx_buffer;
//     uint8_t byte;
    
//     if(uart == UART_ESP) {
//         rx_buffer = &esp_rx_buffer;
//     } else {
//         return 0; 
//     }
    
//     if(line_queue == NULL) return 0;
    
    
//     while(ringbuff_read(rx_buffer, &byte, 1) > 0) {
        
//         if(byte == '\n' || byte == '\r') {
        
//             if(byte == '\r') {
//                 uint8_t next_byte;
//                 if(ringbuff_peek(rx_buffer, 0, &next_byte, 1) > 0) {
//                     if(next_byte == '\n') {
//                         ringbuff_read(rx_buffer, &next_byte, 1);  
//                     }
//                 }
//             }
            
        
//             if(line_index > 0) {
//                 line_buffer[line_index] = '\0';  
                
                
//                 if(line_queue_push(line_queue, line_buffer)) {
//                     line_index = 0;  
//                     return 1;  
//                 }
//             }
            
//             line_index = 0;  
//             continue;
//         }
        

//         if(line_index < (LINE_MAX_LENGTH - 1)) {
//             line_buffer[line_index++] = byte;
//         } else {
            
//             line_index = 0;
//         }
//     }
    
//     return 0;  
// }


void uart_line_process(USART_TypeDef *uart) {
    line_queue_t *line_queue;
    
   
    if(uart == UART_ESP) {
        line_queue = &esp_line_queue;
    } else {
        return;  
    }
    
    
    while(uart_parser_line(uart, line_queue)) {
        
    }
}


line_queue_t* uart_get_line_queue(USART_TypeDef *uart) {
    if(uart == UART_ESP) {
        return &esp_line_queue;
    }
    return NULL;
}

/*
    check esp send to stm have char +
*/
uint8_t uart_check_urc(const char *line) {
    if(line == NULL) return 0;
    
    
    if(line[0] == '+') {
        return 1;
    }
    
    if(strstr(line, "READY") != NULL) return 1;
    if(strstr(line, "WIFI CONNECTED") != NULL) return 1;
    if(strstr(line, "WIFI DISCONNECTED") != NULL) return 1;
    
    return 0;
}

/*
    handle urc 
*/
void uart_process_urc(const char *line) {
    if(line == NULL) return;
    
    
    uart_debug_send_str("[URC] ");
    uart_debug_send_str(line);
    uart_debug_send_str("\r\n");
    
    
    if(strstr(line, "+WIFI_CONNECTED") != NULL) {
        uart_debug_send_str("[URC] WiFi connected!\r\n");
    }
    else if(strstr(line, "+WIFI_DISCONNECTED") != NULL) {
        uart_debug_send_str("[URC] WiFi disconnected!\r\n");
    }
    else if(strstr(line, "+IPD") != NULL) {
        uart_debug_send_str("[URC] Received data!\r\n");
    }
    else if(strstr(line, "+READY") != NULL) {
        uart_debug_send_str("[URC] ESP32 ready!\r\n");
    }
    else if(strstr(line, "+UPDATE") != NULL) {
        uart_debug_send_str("[URC] Update status!\r\n");
    }
    
}

/*
    Parser line auto when seen
*/
uint8_t uart_parser_line(USART_TypeDef *uart, line_queue_t *line_queue) {
    ringbuff_t *rx_buffer;
    uint8_t byte;
    
    if(uart == UART_ESP) {
        rx_buffer = &esp_rx_buffer;
    } else {
        return 0; 
    }
    
    if(line_queue == NULL) return 0;
    
    
    while(ringbuff_read(rx_buffer, &byte, 1) > 0) {
        
        if(byte == '\n' || byte == '\r') {
        
            if(byte == '\r') {
                uint8_t next_byte;
                if(ringbuff_peek(rx_buffer, 0, &next_byte, 1) > 0) {
                    if(next_byte == '\n') {
                        ringbuff_read(rx_buffer, &next_byte, 1);  
                    }
                }
            }
            
        
            if(line_index > 0) {
                line_buffer[line_index] = '\0';  
                
                
                if(uart_check_urc(line_buffer)) {
                    
                    uart_process_urc(line_buffer);
                    line_index = 0;
                    return 1;  
                }
                
                
                if(line_queue_push(line_queue, line_buffer)) {
                    line_index = 0;  
                    return 1;  
                }
            }
            
            line_index = 0;  
            continue;
        }
        

        if(line_index < (LINE_MAX_LENGTH - 1)) {
            line_buffer[line_index++] = byte;
        } else {
            
            line_index = 0;
        }
    }
    
    return 0;  
}