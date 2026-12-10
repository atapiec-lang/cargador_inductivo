/* Aplicacion ESP-IDF: recibe la configuracion y solicita al componente propio que arranque el par PWM. */
/* Importa los GPIO y la frecuencia nominal definidos para esta aplicacion. */
#include "app_config.h"
/* Importa las macros de registro usadas para informar exito o error por la consola. */
#include "esp_log.h"
/* Importa la interfaz publica que define pwm_pair_config_t y pwm_pair_start(). */
#include "pwm_driver.h"

/* Etiqueta que ESP-IDF agrega a los mensajes de esta aplicacion. */
static const char *const TAG = "pwm_demo";

/**
 * @brief Punto de entrada de la aplicacion ESP-IDF, invocado por la tarea principal del framework.
 *
 * Tras el reset, la ROM y el bootloader cargan la aplicacion; ESP-IDF inicializa el sistema y
 * llama esta funcion desde su tarea principal. No recibe argumentos ni devuelve valor, y el
 * proyecto no crea tareas propias. Inicializa el PWM una vez; si tiene exito, LEDC mantiene
 * la generacion por hardware aunque esta funcion retorne y ESP-IDF termine su tarea principal.
 */
void app_main(void)
{
    /* Reune los parametros de la aplicacion en una estructura inmutable durante el arranque. */
    const pwm_pair_config_t config = {
        /* Obtiene de app_config.h el GPIO4 para la ruta sin inversion. */
        .gpio_normal = APP_PWM_A_GPIO,
        /* Obtiene de app_config.h el GPIO5 para la ruta con inversion de salida. */
        .gpio_inverted = APP_PWM_B_GPIO,
        /* Pide al timer la frecuencia nominal definida por la aplicacion: 20000 Hz. */
        .frequency_hz = APP_PWM_FREQUENCY_HZ,
        /* Selecciona el temporizador LEDC 0 que establece el periodo PWM. */
        .timer = LEDC_TIMER_0,
        /* Selecciona el canal LEDC 0, compartido por las dos rutas GPIO. */
        .channel = LEDC_CHANNEL_0,
    };

    /* Solicita al componente propio validar argumentos y configurar timer, canal y salidas. */
    const esp_err_t result = pwm_pair_start(&config);

    /* Si el driver informa un error, no se anuncia exito ni se continua con otro trabajo. */
    if (result != ESP_OK) {
        /* Convierte el codigo esp_err_t a un nombre legible para diagnostico. */
        ESP_LOGE(TAG, "Error al iniciar PWM: %s", esp_err_to_name(result));
        /* Termina app_main(); no se crean tareas ni se intenta una recuperacion adicional. */
        return;
    } // Fin de la rama de error de inicializacion.

    /* Informa configuracion solicitada; no es una medicion electrica de las salidas. */
    ESP_LOGI(TAG, "PWM configurada: %lu Hz, GPIO%d normal y GPIO%d invertido",
             /* Adapta uint32_t al especificador %lu usado en el mensaje. */
             (unsigned long)config.frequency_hz,
             /* Sustituye el primer %d con el numero del GPIO de salida directa. */
             config.gpio_normal,
             /* Sustituye el segundo %d con el numero del GPIO cuya ruta se invierte. */
             config.gpio_inverted);
} // Fin de app_main(); LEDC continua generando mientras el periférico siga habilitado.