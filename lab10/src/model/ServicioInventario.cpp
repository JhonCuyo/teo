#include "model/ServicioInventario.h"

namespace modelo {

void ServicioInventario::registrarItem(const std::string& codigo, const std::string& nombre,
                                       int stockInicial, int stockMinimo) {
    inventario_.registrarItem(Item(codigo, nombre, stockInicial, stockMinimo));
    verificarAlerta(inventario_.buscar(codigo));
}

void ServicioInventario::registrarEntrada(const std::string& codigo, int cantidad) {
    inventario_.aplicar(fabrica_.crearEntrada(codigo, cantidad));
}

void ServicioInventario::registrarSalida(const std::string& codigo, int cantidad) {
    const Item& item = inventario_.aplicar(fabrica_.crearSalida(codigo, cantidad));
    verificarAlerta(item);
}

void ServicioInventario::agregarObservador(IObservadorStock* observador) {
    if (observador) observadores_.push_back(observador);
}

void ServicioInventario::verificarAlerta(const Item& item) {
    if (!item.estaBajoMinimo()) return;
    for (auto* obs : observadores_) obs->onStockBajo(item);
}

} // namespace modelo
