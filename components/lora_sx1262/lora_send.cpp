#include "lora_send.h"
#include <stdio.h>
#include <string.h>

#define TAG "LoRa Send"

sensor_data_t read_sensor_data;
data_packet_t packet;
uint8_t send_buffer[256] = {0}; // Send buffer

void send_lora_data_fsm(void) {
    static LoRa_send_state_t state = SND_IDLE;

    switch(state) {
        case SND_IDLE:
            state = SND_GET_DATA;
            break;

        case SND_GET_DATA:
            if (xSemaphoreTake(sensor_semaphore, pdMS_TO_TICKS(100)) == pdTRUE) {
                // Data is ready to be sent
                if (xQueueReceive(sensor_data_queue, &read_sensor_data, 0) == pdTRUE) {
                    ESP_LOGI(TAG, "Data ready: Temp=%.1f C, Humidity=%.1f %%", read_sensor_data.temperature, read_sensor_data.humidity);
                    packet.id = 1;
                    packet.data = read_sensor_data;
                    memcpy(send_buffer, &packet, sizeof(data_packet_t));
                    state = SND_TRANSMIT;
                } else {
                    xSemaphoreGive(sensor_semaphore); 
                    state = SND_IDLE;
                }
            } else {
                state = SND_IDLE; // Retry getting data silently
            }
            break;

        case SND_TRANSMIT: {
            int16_t result = node->transmit(send_buffer, sizeof(data_packet_t)); // Truyền đúng độ dài của Struct
            if(result == RADIOLIB_ERR_NONE) {
                state = SND_SUCCESS;
            } else {
                state = SND_ERROR;
            }
            break;
        }

        case SND_SUCCESS:
            ESP_LOGI(TAG, "Transmission complete.");
            state = SND_IDLE; 
            break;

        case SND_ERROR:
            ESP_LOGE(TAG, "Transmission error.");
            state = SND_IDLE; 
            break;

        default:
            ESP_LOGW(TAG, "Unknown state! Resetting to IDLE.");
            state = SND_IDLE;
            break;
    }
}


