# Registra el componente de aplicacion y define sus fuentes, includes y dependencias.
idf_component_register(
    # Solo main.c contiene el punto de entrada activo; main.cpp no forma parte del firmware compilado.
    SRCS "main.c"
    # Permite a main.c encontrar include/app_config.h sin rutas relativas en sus includes.
    INCLUDE_DIRS "../include"
    # La aplicacion necesita el driver PWM propio y el componente de registro de ESP-IDF.
    PRIV_REQUIRES pwm_driver log
)