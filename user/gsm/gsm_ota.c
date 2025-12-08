#include "gsm_ota.h"
#include "hardware.h"
#include <string.h>

#include "stm32f10x_flash.h"

#define OTA_TIMEOUT 60000  
#define APP_START_ADDR 0x08002000  
#define FLASH_PAGE_SIZE 1024
#define MAX_FIRMWARE_SIZE (64 * 1024)  

gsm_ota_context_t gsm_ota_context;

static uint8_t ota_buffer[256];
static uint16_t ota_buffer_index = 0;

/*
    init ota 
*/
void gsm_ota_init(gsm_ota_context_t *ctx) {
    if(ctx == NULL) return;
    
    ctx->step = 0;
    ctx->firmware_size = 0;
    ctx->received_size = 0;
    ctx->start_time = 0;
    ctx->retry = 0;
    ota_buffer_index = 0;
}

/*
   delete flash 
*/
static void flash_erase_app_area(void) {
    FLASH_Unlock();
    FLASH_ClearFlag(FLASH_FLAG_EOP | FLASH_FLAG_PGERR | FLASH_FLAG_WRPRTERR);
    
    uint32_t addr = APP_START_ADDR;
    while (addr < (APP_START_ADDR + MAX_FIRMWARE_SIZE)) {
        if(FLASH_ErasePage(addr) != FLASH_COMPLETE) {
            uart_debug_send_str("Flash erase error!\r\n");
            FLASH_Lock();
            return;
        }
        addr += FLASH_PAGE_SIZE;
    }
    
    FLASH_Lock();
    uart_debug_send_str("Flash erased\r\n");
}

/*
    write ota to flash
*/
static uint8_t flash_write_data(uint32_t addr, uint8_t* data, uint16_t len) {
    FLASH_Unlock();
    FLASH_ClearFlag(FLASH_FLAG_EOP | FLASH_FLAG_PGERR | FLASH_FLAG_WRPRTERR);
    
    uint16_t i;
    for (i = 0; i < len; i += 2) {
        uint16_t halfword;
        
        if (i + 1 < len) {
            halfword = data[i] | (data[i + 1] << 8);
        } else {
            halfword = data[i] | 0xFF00;  
        }
        
        if (FLASH_ProgramHalfWord(addr + i, halfword) != FLASH_COMPLETE) {
            FLASH_Lock();
            return 0;
        }
    }
    
    FLASH_Lock();
    return 1;
}

/*
    check urc ota ?
*/
uint8_t gsm_ota_check_urc(const char *line) {
    if(line == NULL) return 0;
    
    if(strstr(line, "+STM32_OTA") != NULL) {
        return 1;
    }
    
    return 0;
}

/*
    handle data esp32
*/
void gsm_ota_handle_urc(const char *line, gsm_ota_context_t *ctx) {
    if(line == NULL || ctx == NULL) return;
    
    uart_debug_send_str("[OTA] ");
    uart_debug_send_str(line);
    uart_debug_send_str("\r\n");
    
    if(strstr(line, "+STM32_OTA_START") != NULL) {
        ctx->step = 2;  // Chờ nhận size
        ctx->received_size = 0;
        ctx->start_time = GetTick_ms();
        uart_debug_send_str("[OTA] Waiting for size...\r\n");
    }
    else if(strstr(line, "+STM32_OTA_SIZE:") != NULL) {
        // Parse size: +STM32_OTA_SIZE:12345
        sscanf(line, "+STM32_OTA_SIZE:%lu", &ctx->firmware_size);
        uart_debug_send_str("[OTA] Firmware size: ");
        // In size...
        
        if(ctx->firmware_size > MAX_FIRMWARE_SIZE) {
            uart_debug_send_str("[OTA] Firmware too large!\r\n");
            ctx->step = 5;  // ERROR
            return;
        }
        
        // Xóa flash
        flash_erase_app_area();
        
        // Bắt đầu nhận dữ liệu
        ctx->step = 3;  // RECEIVING
        ctx->received_size = 0;
        ota_buffer_index = 0;
        uart_debug_send_str("[OTA] Ready to receive firmware...\r\n");
    }
    else if(strstr(line, "+STM32_OTA_COMPLETE") != NULL) {
        // Đã nhận xong, kiểm tra và flash
        if(ctx->received_size == ctx->firmware_size) {
            ctx->step = 4;  // COMPLETE
            uart_debug_send_str("[OTA] Firmware received complete!\r\n");
        } else {
            uart_debug_send_str("[OTA] Size mismatch!\r\n");
            ctx->step = 5;  // ERROR
        }
    }
    else if(strstr(line, "+STM32_OTA_ERROR") != NULL) {
        ctx->step = 5;  // ERROR
        uart_debug_send_str("[OTA] Error from ESP32\r\n");
    }
}


static void handle_ota_data(uint8_t* data, uint16_t len, gsm_ota_context_t *ctx) {
    if(ctx->step != 3) return;  // Chỉ xử lý khi đang ở step 3 (RECEIVING)
    if(ctx->received_size >= ctx->firmware_size) return;
    
    uint32_t write_addr = APP_START_ADDR + ctx->received_size;
    uint16_t to_write = len;
    
    
    if(ctx->received_size + to_write > ctx->firmware_size) {
        to_write = ctx->firmware_size - ctx->received_size;
    }
    
   
    if(flash_write_data(write_addr, data, to_write)) {
        ctx->received_size += to_write;
        
        
        static int last_percent = 0;
        int percent = (ctx->received_size * 100) / ctx->firmware_size;
        if(percent >= last_percent + 5) {
            uart_debug_send_str("[OTA] Progress: ");
            
            last_percent = percent;
        }
        
        
        if(ctx->received_size >= ctx->firmware_size) {
            uart_debug_send_str("[OTA] Firmware received complete!\r\n");
            ctx->step = 4;  
        }
    } else {
        uart_debug_send_str("[OTA] Flash write error!\r\n");
        ctx->step = 5;  
    }
}


void gsm_ota_process(gsm_ota_context_t *ctx) {
    uint32_t current_time;
    
    if(ctx == NULL) return;
    
    current_time = GetTick_ms();
    
   
    if(ctx->step == 2 || ctx->step == 3) {  
        if((current_time - ctx->start_time) > OTA_TIMEOUT) {
            uart_debug_send_str("[OTA] Timeout!\r\n");
            ctx->step = 5; 
        }
    }
    

    switch(ctx->step) {
        case 0:  
            
            break;
            
        case 2:  
            
            break;
            
        case 3:  
            
            if(ESP_Uart_Available() > 0) {
                uint8_t rx_buffer[256];
                uint16_t len = ESP_Uart_GetData(rx_buffer, sizeof(rx_buffer));
                
                if(len > 0) {
                    handle_ota_data(rx_buffer, len, ctx);
                }
            }
            break;
            
        case 4:  
           
            uart_debug_send_str("[OTA] Verifying firmware...\r\n");
            
            
            
            uart_debug_send_str("[OTA] Firmware update complete! Rebooting...\r\n");
            Delay_ms(1000);
            NVIC_SystemReset();  
            break;
            
        case 5:  
            
            uart_debug_send_str("[OTA] Error state, resetting...\r\n");
            ctx->step = 0;  
            ctx->retry = 0;
            Delay_ms(2000);
            break;
            
        default:
            ctx->step = 0; 
            break;
    }
}

