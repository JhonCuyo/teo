#pragma once
#include <chrono>
#include <string>

namespace modelo {

enum class TipoMovimiento { Entrada, Salida };

// Registro inmutable de un movimiento de inventario.
struct Movimiento {
    int id;
    std::string codigoItem;
    TipoMovimiento tipo;
    int cantidad;
    std::chrono::system_clock::time_point fecha;
};

} // namespace modelo
