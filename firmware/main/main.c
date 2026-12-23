#include <stdio.h>
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "amoled_fish_tank";

void app_main(void)
{
    ESP_LOGI(TAG, "amoled-fish-tank scaffold ready (target: Waveshare ESP32-S3-Touch-AMOLED-2.06)");
    while (1) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
