#ifndef LORA_SEND_H
#define LORA_SEND_H

#include "RadioLib.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "freertos/queue.h"
#include "lora_sx1262.h"
#include "sensor_monitor.h" 

typedef enum {
    SND_IDLE,
    SND_GET_DATA,
    SND_TRANSMIT,
    SND_SUCCESS,
    SND_ERROR
} LoRa_send_state_t;

void send_lora_data_fsm(void);

#endif // LORA_SEND_H