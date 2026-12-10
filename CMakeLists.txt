# Fija la version minima de CMake requerida por el sistema de construccion de ESP-IDF.
cmake_minimum_required(VERSION 3.16.0)
# Carga las funciones de proyecto/componentes de ESP-IDF desde la ruta de la instalacion activa.
include($ENV{IDF_PATH}/tools/cmake/project.cmake)
# Declara el nombre del proyecto; ESP-IDF lo usa para generar los artefactos de compilacion.
project(cargador_inductivo_prueba_concepto)
