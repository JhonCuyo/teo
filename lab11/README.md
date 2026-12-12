# Sistema de Gestion de Inventarios y Alertas de Stock (Bodega) - Lab 11

Proyecto de Investigacion Formativa II - Laboratorio 11, Tecnologia de Objetos (EPIS - UNSA).
Evolucion del prototipo MVC en C++20 con POO avanzada, patrones de diseño, concurrencia y experimentacion controlada.

## Requisitos
- Compilador C++20 (Clang/LLVM-MinGW 23+, GCC 11+ o MSVC 2022)
- CMake 3.16+
- Qt 6 (opcional para la interfaz grafica; el modelo inventario_modelo es C++20 puro)

## Compilacion y Ejecucion
    cmake -S . -B build
    cmake --build build
    ctest --test-dir build --output-on-failure
    ./build/benchmark_concurrencia

## Licencia
Codigo bajo licencia MIT (ver LICENSE).
