#ifndef __GSM_UTILITIES_H__
#define __GSM_UTILITIES_H__

/*
    include
*/
#include "hardware.h"
#include <stdint.h>

/*
    define 
*/
#define LINE_QUEUE_MAX_SIZE 10
#define LINE_MAX_LENGTH 256

/*
    structure for queue
*/

typedef struct 
{
    char lines[LINE_QUEUE_MAX_SIZE][LINE_MAX_LENGTH];
    uint8_t head; 
    uint8_t tail;
    uint8_t count;
}line_queue_t;

/*
    init queue 
*/
void line_queue_init(line_queue_t *queue);

/*
    push 1 line to queue 
    return 1 if success, else 0 full queue
*/
uint8_t line_queue_push(line_queue_t *queue, const char *line);

/*
    pop 1 line in queue
    return 1 if have data, else 0 queue null
*/
uint8_t line_queue_pop(line_queue_t *queue, char *line);
/*
    check queue NULL
*/
uint8_t line_queue_is_empty(line_queue_t *queue);

/*
    check queue full
*/
uint8_t line_queue_is_full(line_queue_t *queue);

/*
    parser 1 line in raw buffer to queue
    return 1 if parser success 1 line else 0 is not full line 
*/
uint8_t uart_parser_line(USART_TypeDef *uart, line_queue_t *line_queue);

/*
    parser more line 
*/
void uart_line_process(USART_TypeDef *uart);


uint8_t line_queue_get_count(line_queue_t *queue);


line_queue_t* uart_get_line_queue(USART_TypeDef *uart);


uint8_t uart_check_urc(const char *line);
void uart_process_urc(const char *line);

#endif // __GSM_UTILITIES_H__