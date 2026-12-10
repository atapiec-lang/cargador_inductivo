# Cargador inductivo de baja potencia

Firmware en C para el emisor de una prueba de concepto de transferencia inalámbrica de energía. El ESP32-S3 genera dos señales PWM complementarias para un puente H L298N. El puente excita el tanque LC serie del emisor. En el receptor, el tanque LC paralelo capta energía por acoplamiento magnético y, tras rectificar y filtrar la tensión, alimenta un LED verde con una resistencia en serie.

En la demostración, con una fuente de 5 V para el puente H, el LED encendió de forma continua con las bobinas cercanas y alineadas. Su intensidad disminuyó al separarlas.

## Compilación y carga

Usa una ESP32-S3-DevKitC-1 con **16 MB de flash** y PlatformIO. El entorno `esp32-s3-devkitc-1` fija la plataforma Espressif32 en la versión 6.9.0 y usa ESP-IDF.

1. Abre en VS Code la carpeta que contiene `platformio.ini`.
2. Conecta la placa por USB y abre una terminal de PlatformIO en esa carpeta.
3. Compila, carga el firmware y abre el monitor serie con estos comandos. Detén la secuencia si algún comando falla.

```sh
pio run -e esp32-s3-devkitc-1
pio run -e esp32-s3-devkitc-1 -t upload
pio device monitor -b 115200
```

En Windows, si la compilación falla por la longitud de las rutas, abre una copia del repositorio desde una ruta corta, por ejemplo `C:\pio\cargador`.

## PWM del emisor

| Parámetro | Configuración |
| --- | --- |
| Salida directa | GPIO4 |
| Salida invertida | GPIO5 |
| Frecuencia nominal | 20 kHz, equivalente a un período de 50 µs |
| Ciclo útil | 50 % |
| Periférico | LEDC en modo de baja velocidad, temporizador 0 y canal 0 |
| Resolución | 10 bits, con 512 pasos activos de 1024 |

`app_main()` lee los parámetros de `app_config.h` y llama a `pwm_pair_start()`. El controlador enruta el mismo canal LEDC a dos GPIO e invierte su polaridad en GPIO5. El periférico mantiene las señales después de que termina `app_main()`. La configuración actual no introduce tiempo muerto entre las salidas.

## Archivos del proyecto

| Ruta | Función |
| --- | --- |
| [src/main.c](src/main.c) | Inicialización y registro del resultado por consola |
| [include/app_config.h](include/app_config.h) | Selección de pines y frecuencia solicitada |
| [components/pwm_driver/](components/pwm_driver/) | Controlador LEDC e interfaz del componente |
| [platformio.ini](platformio.ini) | Entorno de compilación y carga |
| [docs/](docs/) | Informe técnico del firmware |

El informe describe el flujo de arranque y la configuración del periférico. [Leer el informe en PDF](docs/Informe_firmware_emisor_inductivo.pdf).
