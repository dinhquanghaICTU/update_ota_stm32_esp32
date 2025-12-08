#include "gsm_data_layer.h"
#include "hardware.h"
#include <string.h>

#define TIME_OUT 2000

gsm_data_layer_t gsm_context;

typedef struct {
    char cmd_at[16];
    char cmd_check_network[16];
    char cmd_status[16];
}at_cmd_t;

at_cmd_t commands = {
    .cmd_at = "AT\r\n",
    .cmd_check_network = "AT+CHECK_CONNECT_WF\r\n",
};

/*
    init data layer
*/
void gsm_data_layer_init(gsm_data_layer_t *ctx){
    if(ctx == NULL) return;
    
    ctx->retry = 0;
    ctx->start_time = 0;
    ctx->step = 0;
    ctx->timeout = TIME_OUT;  
}

/*
    Process data layer 
*/
void gsm_data_layer_process(gsm_data_layer_t *ctx){
    if(ctx == NULL) return;
    
    
    gsm_change_state(ctx);
}

uint8_t gsm_data_layer_check_response(const char *line, const char *expected){
    if(line == NULL || expected == NULL) {
        return 0;
    }
    
    // Tìm expected trong line
    if(strstr(line, expected) != NULL) {
        return 1;
    }
    
    return 0;
}
/*
    handle error and retry 
*/

void handle_error(gsm_data_layer_t *state) {
    state->retry++;
    if(state->retry >= 3) {
        uart_debug_send_str("Max retry reached!\r\n");
        state->step = 0;  
    } else {
        state->step = 1;  
    }
}

/*
    check time_out
*/
uint8_t check_timeout(gsm_data_layer_t *state) {
    uint32_t elapsed = GetTick_ms() - state->start_time;
    if(elapsed > state->timeout) {
        return 1;  
    }
    return 0;  
}

/*
    change state
*/
void gsm_change_state(gsm_data_layer_t *state) {  
    char line[256];
    line_queue_t *esp_queue;
    uint32_t current_time;
    
    if(state == NULL) return;
    
    esp_queue = uart_get_line_queue(UART_ESP);
    if(esp_queue == NULL) return;
    
    current_time = GetTick_ms();
    
    switch(state->step) {
        case 0:  
            state->step = 1;
            state->retry = 0;
            break;
            
        case 1: 
            ESP_Uart_SendStr(commands.cmd_at);
            uart_debug_send_str("Send: AT\r\n");
            
            
            state->start_time = current_time;
            state->step = 2;
            break;
            
        case 2:  
            
            if(check_timeout(state)) {
                uart_debug_send_str("Timeout\r\n");
                handle_error(state);
                break;
            }
            
           
            if(!line_queue_is_empty(esp_queue)) {
                if(line_queue_pop(esp_queue, line)) {
                    uart_debug_send_str("Received: ");
                    uart_debug_send_str(line);
                    uart_debug_send_str("\r\n");
                    
                    if(strstr(line, "OK") != NULL) {
                        uart_debug_send_str("AT OK!\r\n");
                        state->step = 3;  
                        state->retry = 0;  
                    }
                    else if(strstr(line, "ERROR") != NULL) {
                        uart_debug_send_str("AT ERROR\r\n");
                        handle_error(state);
                    }
                }
            }
            break;
            
        case 3:  
            ESP_Uart_SendStr(commands.cmd_check_network);
            uart_debug_send_str("Send: CHECK_NETWORK\r\n");
            state->start_time = current_time;
            state->step = 4; 
            break;
            
        case 4:  
            if(check_timeout(state)) {
                uart_debug_send_str("Network check timeout\r\n");
                handle_error(state);
                break;
            }
            if(!line_queue_is_empty(esp_queue)) {
                if(line_queue_pop(esp_queue, line)) {
                    if(strstr(line, "NETWORK_OK") != NULL) {
                        uart_debug_send_str("Network OK\r\n");
                        state->step = 0; 
                    }
                    else if(strstr(line, "ERROR") != NULL) {
                        handle_error(state);
                    }
                }
            }
            break;
            
        default:
            state->step = 0;
            break;
    }
}