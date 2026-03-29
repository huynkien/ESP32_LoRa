#ifndef SENSOR_MONITOR_H
#define SENSOR_MONITOR_H

#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "freertos/queue.h"

typedef struct {
    float temperature;
    float humidity;
} sensor_data_t;     

extern QueueHandle_t      sensor_data_queue;
extern SemaphoreHandle_t  sensor_semaphore;

void task_monitor_sensors(void* pvParameters);
                                              
#endif // SENSOR_MONITOR_H