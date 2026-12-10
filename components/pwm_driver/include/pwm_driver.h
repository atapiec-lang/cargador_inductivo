/* Interfaz publica: define la configuracion que la aplicacion entrega al controlador PWM. */
/* Evita incluir esta cabecera mas de una vez durante una misma unidad de compilacion. */
#pragma once

/* Proporciona uint32_t para representar la frecuencia en hercios con ancho fijo. */
#include <stdint.h>
/* Proporciona tipos de temporizador, canal y estructuras de configuracion LEDC. */
#include "driver/ledc.h"
/* Proporciona esp_err_t y codigos de resultado usados por el contrato de la API. */
#include "esp_err.h"

/* Parametros de hardware y temporizacion consumidos por pwm_pair_start(). */
typedef struct {
    /* GPIO de la ruta cuya salida mantiene la polaridad directa del canal. */
    int gpio_normal;
    /* GPIO de la segunda ruta; el controlador solicita inversion de su salida. */
    int gpio_inverted;
    /* Frecuencia objetivo del temporizador LEDC, expresada en ciclos por segundo. */
    uint32_t frequency_hz;
    /* Temporizador LEDC al que se vincula el canal configurado. */
    ledc_timer_t timer;
    /* Canal LEDC cuyo flujo se enruta a ambos GPIO. */
    ledc_channel_t channel;
} pwm_pair_config_t; /* Tipo de datos que agrupa la configuracion del par de salidas. */

/**
 * @brief Configura un temporizador y enruta un canal LEDC a dos GPIO, invirtiendo la segunda ruta.
 *
 * @param config Puntero a la configuracion; debe ser distinto de NULL e indicar frecuencia positiva,
 *               GPIO validos y diferentes, ademas de timer y canal admitidos por LEDC.
 * @return ESP_OK si las dos rutas se configuraron; de lo contrario, propaga el error de ESP-IDF
 *         o ESP_ERR_INVALID_ARG para los argumentos que valida esta funcion.
 * @note Usa 10 bits y duty 512 (50 %); no configura tiempo muerto entre las salidas.
 */
esp_err_t pwm_pair_start(const pwm_pair_config_t *config);