#include "lora_recv.h"
#include <stdio.h>
#include <string.h>

#define TAG "LoRa Recv"

uint8_t recv_buffer[256];
data_packet_t received_packet;

void recv_lora_data_fsm(void) {
    static LoRa_receive_state_t state = RCV_IDLE;

    switch(state) {
        case RCV_IDLE:
            memset(recv_buffer, 0, sizeof(recv_buffer));
            state = RCV_RECEIVE;
            break;

        case RCV_RECEIVE: {
            int16_t result = node->receive(recv_buffer, sizeof(recv_buffer));
            if(result == RADIOLIB_ERR_NONE) {
                state = RCV_PROCESS;
            } else if (result == RADIOLIB_ERR_RX_TIMEOUT) {
                state = RCV_IDLE; 
            } else {
                ESP_LOGE(TAG, "Receive failed! Error code: %d", result);
                state = RCV_ERROR;
            }
            break;
        }

        case RCV_PROCESS:
            // Check start byte
            if (recv_buffer[0] == 0x99) {
                memcpy(&received_packet, recv_buffer, sizeof(data_packet_t));
                
                ESP_LOGI(TAG, "Node ID: %d, Temp: %.2f C, Humidity: %.2f %%", received_packet.id, received_packet.data.temperature, received_packet.data.humidity);
                ESP_LOGI(TAG, "RSSI: %.2f dBm, SNR: %.2f dB", node->getRSSI(), node->getSNR());

                state = RCV_SUCCESS;
            } else {
                ESP_LOGW(TAG, "Invalid Start Byte: 0x%02X. Discarding packet.", recv_buffer[0]);
                state = RCV_IDLE;
            }
            break;

        case RCV_SUCCESS:
            state = RCV_IDLE;
            break;

        case RCV_ERROR:
            ESP_LOGW(TAG, "Recovering from error...");
            vTaskDelay(pdMS_TO_TICKS(100));
            state = RCV_IDLE;
            break;

        default:
            state = RCV_IDLE;
            break;
    }
}