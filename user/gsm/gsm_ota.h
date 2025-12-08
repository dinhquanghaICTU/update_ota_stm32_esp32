#ifndef __GSM_OTA_H__
#define __GSM_OTA_H__

#include "hardware.h"
#include "uart.h"
#include "gsm_utilities.h"
#include <stdint.h>


/* OTA Context */
typedef struct {
    uint8_t step;
    uint32_t firmware_size;
    uint32_t received_size;
    uint32_t start_time;
    uint8_t retry;
} gsm_ota_context_t;

/* Function prototypes */
void gsm_ota_init(gsm_ota_context_t *ctx);
void gsm_ota_process(gsm_ota_context_t *ctx);
uint8_t gsm_ota_check_urc(const char *line);
void gsm_ota_handle_urc(const char *line, gsm_ota_context_t *ctx);

/* Global OTA context */
extern gsm_ota_context_t gsm_ota_context;

#endif // __GSM_OTA_H__

