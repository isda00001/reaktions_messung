#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "driver/i2c_master.h"

#include "app_config.h"
#include "display.h"

static const char *TAG = "MAIN";
static i2c_master_bus_handle_t s_i2c_bus_handle = NULL;

static esp_err_t i2c_bus_init(void)
{
    i2c_master_bus_config_t bus_config = {
        .clk_source                   = I2C_CLK_SRC_DEFAULT,
        .i2c_port                     = APP_I2C_PORT,
        .scl_io_num                   = APP_I2C_SCL_PIN,
        .sda_io_num                   = APP_I2C_SDA_PIN,
        .glitch_ignore_cnt            = 7,
        .flags.enable_internal_pullup = true,
    };
    esp_err_t ret = i2c_new_master_bus(&bus_config, &s_i2c_bus_handle);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "I2C bus init failed: %s", esp_err_to_name(ret));
        return ret;
    }
    ESP_LOGI(TAG, "I2C bus initialized");
    return ESP_OK;
}

void app_main(void)
{
    ESP_LOGI(TAG, "=== SSD1306 Display Test ===");

    if (i2c_bus_init() != ESP_OK) return;
    if (ssd1306_init(s_i2c_bus_handle) != ESP_OK) return;

    // Erst Display komplett leeren
    fb_clear();
    fb_update_display();
    vTaskDelay(pdMS_TO_TICKS(50));

    // Dann Text schreiben
    fb_clear();
    fb_draw_string(0, 0, "ESP32-C6_Hello");
    fb_update_display();

    ESP_LOGI(TAG, "Display test complete.");

    uint32_t count = 0;
    char line[22];
    while (1) {
        vTaskDelay(pdMS_TO_TICKS(1000));
        count++;
        snprintf(line, sizeof(line), "Uptime: %lus", (unsigned long)count);
        fb_clear();
        fb_draw_string(0, 0, "ESP32-C6_Hello");
        fb_update_display();
    }
}