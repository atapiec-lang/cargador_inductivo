/* Implementacion del componente: valida parametros y configura el periférico LEDC y las rutas GPIO. */
/* Importa el contrato publico, los tipos LEDC y los codigos de error de la funcion implementada. */
#include "pwm_driver.h"

/* Declara NULL para comprobar que el puntero de configuracion no sea nulo. */
#include <stddef.h>
/* Proporciona la validacion de GPIO de salida y la restauracion del pin durante la limpieza. */
#include "driver/gpio.h"

/**
 * @brief Inicia la salida LEDC directa y una segunda ruta con la polaridad invertida.
 *
 * @param config Configuracion de frecuencia, GPIO, temporizador y canal.
 * @return ESP_OK al completar ambas rutas, ESP_ERR_INVALID_ARG ante los parametros comprobados
 *         aqui, o el codigo de error devuelto por la API LEDC.
 * @note La CPU realiza estas llamadas una vez; el periférico LEDC genera los ciclos posteriormente.
 */
esp_err_t pwm_pair_start(const pwm_pair_config_t *config)
{
    /* Rechaza una estructura inexistente o una frecuencia nula antes de acceder a sus campos. */
    if (config == NULL || config->frequency_hz == 0 ||
        /* Cada pin debe ser un GPIO que el ESP32-S3 permita usar como salida digital. */
        !GPIO_IS_VALID_OUTPUT_GPIO(config->gpio_normal) ||
        /* La segunda ruta tambien debe poder conducir una salida. */
        !GPIO_IS_VALID_OUTPUT_GPIO(config->gpio_inverted) ||
        /* No permite enrutar las dos polaridades al mismo GPIO. */
        config->gpio_normal == config->gpio_inverted) {
        /* Informa argumentos invalidos sin haber configurado aun el temporizador ni los pines. */
        return ESP_ERR_INVALID_ARG;
    } // Fin de las validaciones propias de los argumentos.

    /* Estructura que describe la base de tiempo comun del canal LEDC. */
    const ledc_timer_config_t timer = {
        /* Selecciona el modo de baja velocidad disponible para el LEDC del ESP32-S3. */
        .speed_mode = LEDC_LOW_SPEED_MODE,
        /* Usa 10 bits: el periodo se divide en 2^10 = 1024 posiciones de duty. */
        .duty_resolution = LEDC_TIMER_10_BIT,
        /* Toma el indice de temporizador 0 que entrego la aplicacion. */
        .timer_num = config->timer,
        /* Solicita la frecuencia recibida; para este proyecto son 20000 Hz nominales. */
        .freq_hz = config->frequency_hz,
        /* Deja que ESP-IDF elija una fuente/divisor compatibles; el firmware no fija el reloj efectivo. */
        .clk_cfg = LEDC_AUTO_CLK,
    }; // Fin de la descripcion del temporizador.

    /* Programa el timer LEDC; el driver configura la base de tiempo usada por el canal. */
    esp_err_t result = ledc_timer_config(&timer);
    /* Propaga el fallo del SDK; en este caso no se llega a configurar ningun canal o GPIO. */
    if (result != ESP_OK) {
        /* Devuelve sin ocultar el codigo de error producido por ESP-IDF. */
        return result;
    } // Fin de la comprobacion del temporizador.

    /* Estructura reutilizable primero para GPIO normal y luego para la ruta invertida. */
    ledc_channel_config_t output = {
        /* Primera asociacion: usa config->gpio_normal (GPIO4 en esta aplicacion). */
        .gpio_num = config->gpio_normal,
        /* Debe coincidir con el modo de baja velocidad del temporizador. */
        .speed_mode = LEDC_LOW_SPEED_MODE,
        /* Usa el canal 0 solicitado por la aplicacion, dependiente del timer configurado arriba. */
        .channel = config->channel,
        /* No se requieren interrupciones: LEDC produce el PWM por hardware. */
        .intr_type = LEDC_INTR_DISABLE,
        /* Vincula el canal al timer 0, que determina frecuencia y resolucion. */
        .timer_sel = config->timer,
        /* 512 de 1024 pasos equivale al 50 %: unos 25 us altos en un periodo nominal de 50 us. */
        .duty = 512, // 50 % de los 1024 pasos del periodo.
        /* Inicia el pulso en el comienzo del periodo, sin desplazamiento de fase. */
        .hpoint = 0,
    }; // Fin de la configuracion inicial del canal para la salida directa.

    /* Configura el canal y enruta la primera salida por la matriz GPIO hacia GPIO4. */
    result = ledc_channel_config(&output);
    /* Si falla, devuelve el error; esta rama no deshabilita explicitamente el timer ya configurado. */
    if (result != ESP_OK) {
        /* Propaga el error de ESP-IDF sin continuar con la segunda ruta. */
        return result;
    } // Fin de la configuracion de la salida directa.

    /* Cambia solo el destino GPIO: la segunda ruta reutiliza canal, timer, duty y hpoint. */
    output.gpio_num = config->gpio_inverted;
    /* Invierte en el enrutamiento de salida la polaridad de este mismo canal LEDC. */
    output.flags.output_invert = 1;

    /* Vuelve a asociar el canal con el segundo pin; ambas rutas comparten frecuencia y duty base. */
    result = ledc_channel_config(&output);
    /* Si falla la ruta invertida, se intenta detener el canal y liberar el GPIO normal ya asociado. */
    if (result != ESP_OK) {
        /* Detiene la generacion del canal en modo baja velocidad y fija el nivel inactivo solicitado (0). */
        ledc_stop(LEDC_LOW_SPEED_MODE, config->channel, 0);
        /* Restaura GPIO4 a su estado por defecto tras retirar la salida directa. */
        gpio_reset_pin(config->gpio_normal);
        /* Los resultados de ambas operaciones de limpieza no se comprueban en esta version. */
    } // Fin de la limpieza parcial ante error al enrutar la segunda salida.

    /* Devuelve ESP_OK si ambas configuraciones funcionaron o el error de la ultima llamada LEDC. */
    return result;
} // Fin de pwm_pair_start(); no se programa dead time entre las salidas.