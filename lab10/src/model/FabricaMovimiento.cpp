#include "model/FabricaMovimiento.h"
#include <stdexcept>

namespace modelo {

Movimiento FabricaMovimiento::crearEntrada(const std::string& codigoItem, int cantidad) {
    return crear(codigoItem, TipoMovimiento::Entrada, cantidad);
}

Movimiento FabricaMovimiento::crearSalida(const std::string& codigoItem, int cantidad) {
    return crear(codigoItem, TipoMovimiento::Salida, cantidad);
}

Movimiento FabricaMovimiento::crear(const std::string& codigoItem, TipoMovimiento tipo, int cantidad) {
    if (codigoItem.empty()) throw std::invalid_argument("Debe indicar el codigo del item");
    if (cantidad <= 0) throw std::invalid_argument("La cantidad debe ser mayor que cero");
    return Movimiento{siguienteId_++, codigoItem, tipo, cantidad,
                      std::chrono::system_clock::now()};
}

} // namespace modelo
