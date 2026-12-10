/* Configuracion de aplicacion: concentra los GPIO y la frecuencia enviados al controlador PWM. */
/* GPIO de la ruta directa LEDC; el cableado fisico determina su conexion al puente L298N. */
#pragma once

/* Salida directa en GPIO4 y ruta con polaridad invertida en GPIO5. */
#define APP_PWM_A_GPIO 4
#define APP_PWM_B_GPIO 5
/* Frecuencia nominal solicitada al temporizador LEDC: 20 kHz (periodo nominal de 50 us). */
#define APP_PWM_FREQUENCY_HZ 20000U