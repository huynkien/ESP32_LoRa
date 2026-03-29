#include "sensor_monitor.h"

#define TAG "Sensor monitor"

QueueHandle_t     sensor_data_queue = xQueueCreate(1, sizeof(sensor_data_t));
SemaphoreHandle_t sensor_semaphore  = xSemaphoreCreateBinary();

void task_monitor_sensors(void* pvParameters) {
    while(true) {
        // Simulate sensor data reading
        sensor_data_t data;
        data.temperature = 25.0 + (rand() % 100) / 10.0;
        data.humidity = 50.0 + (rand() % 100) / 10.0;

        ESP_LOGI(TAG, "Temperature: %.1f C, Humidity: %.1f %%", data.temperature, data.humidity);

        // Send the sensor data to the queue for processing
        if(xQueueOverwrite(sensor_data_queue, &data) != pdPASS) {
            ESP_LOGE(TAG, "Failed to send sensor data to queue");
        }

        xSemaphoreGive(sensor_semaphore);

        vTaskDelay(3000 / portTICK_PERIOD_MS);
    }
}