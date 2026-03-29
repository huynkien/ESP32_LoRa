#ifndef LORA_SX1262_H
#define LORA_SX1262_H

#include "RadioLib.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "lora_send.h"
#include "lora_recv.h"
#include "sensor_monitor.h"

// SPI pins
#define LORA_BUSY   22
#define LORA_RST     4
#define LORA_DIO1   21
#define LORA_MISO   19
#define LORA_MOSI   23
#define LORA_SCK    18
#define LORA_CS      5

// LoRa parameters
#define LORA_FREQUENCY          868.0
#define LORA_BANDWIDTH          125.0
#define LORA_SPREADING_FACTOR       9
#define LORA_CODING_RATE            7
#define LORA_SYNC_WORD           0x12
#define LORA_POWER                  6
#define LORA_PREAMBLE_LENGTH        8
#define LORA_TCXO_VOLTAGE         3.3
#define LORA_USE_REGULATOR_LDO  false

extern SX1262* node;

typedef struct {
    uint8_t start_byte = 0x99;
    uint8_t id;
    sensor_data_t data;
} data_packet_t;

int16_t super_init(SX1262* node);
bool init_lora_sx1262();
void task_lora_transmit(void* pvParameters);
void task_lora_receive(void* pvParameters);

#endif 