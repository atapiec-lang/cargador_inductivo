# Registra el componente reutilizable que implementa el par de salidas PWM.
idf_component_register(
    # Compila la implementacion del controlador LEDC de este componente.
    SRCS "pwm_driver.c"
    # Publica pwm_driver.h a los componentes que declaren dependencia de pwm_driver.
    INCLUDE_DIRS "include"
    # Dependencia publica: la cabecera expuesta usa tipos y enumeraciones de LEDC.
    REQUIRES esp_driver_ledc
    # Dependencia privada: solo la implementacion usa las funciones del driver GPIO.
    PRIV_REQUIRES esp_driver_gpio
)