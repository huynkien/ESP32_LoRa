#ifndef LORA_RECV_H
#define LORA_RECV_H

#include "RadioLib.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "lora_sx1262.h"

typedef enum {
    RCV_IDLE,
    RCV_RECEIVE,
    RCV_PROCESS,
    RCV_SUCCESS,
    RCV_ERROR
} LoRa_receive_state_t;

void recv_lora_data_fsm(void);

#endif // LORA_RECV_H