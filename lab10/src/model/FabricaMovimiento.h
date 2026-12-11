#pragma once
#include "model/Movimiento.h"

namespace modelo {

// Patrón creacional: Factory.
// Centraliza la creación de movimientos: valida cantidad, asigna id
// correlativo y fecha. Los clientes no construyen Movimiento a mano.
class FabricaMovimiento {
public:
    Movimiento crearEntrada(const std::string& codigoItem, int cantidad);
    Movimiento crearSalida(const std::string& codigoItem, int cantidad);

private:
    Movimiento crear(const std::string& codigoItem, TipoMovimiento tipo, int cantidad);
    int siguienteId_ = 1;
};

} // namespace modelo
