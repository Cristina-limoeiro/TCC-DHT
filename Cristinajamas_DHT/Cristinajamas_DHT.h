#ifndef CRISTINAJAMAS_DHT_H
#define CRISTINAJAMAS_DHT_H

#include "esp_err.h"
#include "driver/gpio.h"

/**
 * @brief Lê temperatura e umidade do sensor DHT22.
 * 
 * @param pin GPIO usado para comunicação com o sensor.
 * @param temperature Ponteiro para armazenar temperatura em °C.
 * @param humidity Ponteiro para armazenar umidade em %.
 * @return esp_err_t Código de erro da leitura (ESP_OK se sucesso).
 */
esp_err_t cristinajamas_dht_read(gpio_num_t pin, float *temperatura, float *umidade);

#endif // CRISTINAJAMAS_DHT_H



