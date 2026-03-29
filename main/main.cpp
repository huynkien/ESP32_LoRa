#include <stdio.h>
#include "esp_log.h"
#include "RadioLib.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "lora_sx1262.h"
#include "sensor_monitor.h"

#define TAG "Main"

#define IS_TRANSMITTER 0

extern "C" void app_main(void)
{
    init_lora_sx1262(); // initialize LoRa SX1262 node

    #if IS_TRANSMITTER
        xTaskCreate(task_monitor_sensors, "task_monitor_sensors", 4096, NULL, 1, NULL);
        xTaskCreate(task_lora_transmit, "task_lora_transmit", 4096, NULL, 1, NULL);
        ESP_LOGI(TAG, "Transmit LoRa SX1262 Node");
    #else
        xTaskCreate(task_lora_receive, "task_lora_receive", 4096, NULL, 1, NULL);
        ESP_LOGI(TAG, "Receive LoRa SX1262 Node");
    #endif
}
