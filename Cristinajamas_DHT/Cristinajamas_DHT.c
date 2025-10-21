#include "Cristinajamas_DHT.h"
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_rom_sys.h"

#define DHT_DATA_BITS 40

static esp_err_t dht_wait(int level, uint32_t timeout_us, gpio_num_t pin) {
    uint32_t t = 0;
    while (gpio_get_level(pin) == level) {
        if (++t > timeout_us) return ESP_ERR_TIMEOUT;
        esp_rom_delay_us(1);
    }
    return ESP_OK;
}

esp_err_t cristinajamas_dht_read(gpio_num_t pin, float *temperatura, float *umidade) {
    uint8_t data[5] = {0};

    gpio_set_direction(pin, GPIO_MODE_OUTPUT);
    gpio_set_level(pin, 0);
    vTaskDelay(pdMS_TO_TICKS(20));
    gpio_set_level(pin, 1);
    esp_rom_delay_us(40);
    gpio_set_direction(pin, GPIO_MODE_INPUT);

    if (dht_wait(0, 80, pin) != ESP_OK) return ESP_ERR_TIMEOUT;
    if (dht_wait(1, 80, pin) != ESP_OK) return ESP_ERR_TIMEOUT;

    for (int i = 0; i < DHT_DATA_BITS; i++) {
        if (dht_wait(0, 50, pin) != ESP_OK) return ESP_ERR_TIMEOUT;

        uint32_t t = 0;
        while (gpio_get_level(pin) == 1) {
            esp_rom_delay_us(1);
            if (++t > 100) return ESP_ERR_TIMEOUT;
        }

        data[i / 8] <<= 1;
        if (t > 40) data[i / 8] |= 1;
    }

    uint8_t checksum = data[0] + data[1] + data[2] + data[3];
    if (checksum != data[4]) return ESP_ERR_INVALID_CRC;

    *umidade = (data[0] << 8 | data[1]) * 0.1f;
    *temperatura = (data[2] << 8 | data[3]) * 0.1f;

    return ESP_OK;
}