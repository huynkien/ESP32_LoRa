#include "lora_sx1262.h"
#include "lora_send.h"
#include "lora_recv.h"
#include "EspHal.h"

static const char* TAG = "LoRa_SX1262";

SX1262* node;

int16_t super_init(SX1262* node) {
    // this function is used to begin the node for 
    // compact initialization in init_lora_sx1262
    return  node->begin(LORA_FREQUENCY, 
                        LORA_BANDWIDTH, 
                        LORA_SPREADING_FACTOR, 
                        LORA_CODING_RATE, 
                        LORA_SYNC_WORD, 
                        LORA_POWER, 
                        LORA_PREAMBLE_LENGTH, 
                        LORA_TCXO_VOLTAGE, 
                        LORA_USE_REGULATOR_LDO
                        );                
}

bool init_lora_sx1262() {
    // initialize SX1262
    EspHal* hal = new EspHal(LORA_SCK, LORA_MISO, LORA_MOSI);
    node = new SX1262(new Module(hal, LORA_CS, LORA_DIO1, LORA_RST, LORA_BUSY));

    int16_t state = super_init(node);
    int retries = 5;
    // Retry few time if initialization fails
    while(state != RADIOLIB_ERR_NONE && retries > 0) {
        ESP_LOGW(TAG, "Init failed (%d). Retrying...", state);
        vTaskDelay(pdMS_TO_TICKS(1000)); // Wait a second before retrying
        state = super_init(node);
        retries--;
    }
    // Complete failure
    if (state != RADIOLIB_ERR_NONE) {
        ESP_LOGE(TAG, "LoRa module completely failed to start.");
        return false;
    }
    // Initialization successful
    ESP_LOGI(TAG, "LoRa module initialized successfully.");
    return true;
}

void task_lora_transmit(void* pvParameters) {
    while(1) {
        send_lora_data_fsm();
        vTaskDelay(100 / portTICK_PERIOD_MS); // Run FSM every 100ms
    }
}

void task_lora_receive(void* pvParameters) {
    while(1) {
        recv_lora_data_fsm();
        vTaskDelay(100 / portTICK_PERIOD_MS);
    }
}