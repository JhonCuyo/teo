cmake_minimum_required(VERSION 3.16)
project(InventarioBodega VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ---------- Modelo: C++20 puro, SIN dependencias de Qt ----------
add_library(inventario_modelo STATIC
    src/model/Item.cpp
    src/model/FabricaMovimiento.cpp
    src/model/Inventario.cpp
    src/model/ServicioInventario.cpp
)
target_include_directories(inventario_modelo PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

# ---------- Aplicación Qt 6 (Vista + Controlador) ----------
find_package(Qt6 REQUIRED COMPONENTS Widgets)
set(CMAKE_AUTOMOC ON)

add_executable(inventario_app
    src/main.cpp
    src/controller/InventarioController.cpp
    src/controller/InventarioController.h
    src/view/VentanaPrincipal.cpp
    src/view/VentanaPrincipal.h
)
target_link_libraries(inventario_app PRIVATE inventario_modelo Qt6::Widgets)

# ---------- Pruebas unitarias del modelo (CTest) ----------
enable_testing()
add_executable(pruebas_modelo tests/test_modelo.cpp)
target_link_libraries(pruebas_modelo PRIVATE inventario_modelo)
add_test(NAME pruebas_modelo COMMAND pruebas_modelo)
add_executable(benchmark_concurrencia tests/benchmark_concurrencia.cpp)
target_link_libraries(benchmark_concurrencia PRIVATE inventario_modelo)
add_test(NAME benchmark_concurrencia COMMAND benchmark_concurrencia)