#ifndef __GSM_DATA_LAYER_H__
#define __GSM_DATA_LAYER_H__  

#include "hardware.h"
#include "uart.h"
#include "gsm_utilities.h"


typedef struct 
{
    uint8_t step;
    uint8_t retry;
    uint32_t timeout;
    uint32_t start_time;
}gsm_data_layer_t;

/* Function prototypes */
void gsm_data_layer_init(gsm_data_layer_t *ctx);
void gsm_data_layer_process(gsm_data_layer_t *ctx);
void gsm_change_state(gsm_data_layer_t *ctx);
uint8_t gsm_data_layer_check_response(const char *line, const char *expected);


extern gsm_data_layer_t gsm_context;

#endif // __GSM_DATA_LAYER_H__