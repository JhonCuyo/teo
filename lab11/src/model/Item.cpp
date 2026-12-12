#include "model/Item.h"
#include <stdexcept>

namespace modelo {

Item::Item(std::string codigo, std::string nombre, int stock, int stockMinimo)
    : codigo_(std::move(codigo)), nombre_(std::move(nombre)),
      stock_(stock), stockMinimo_(stockMinimo) {
    if (codigo_.empty()) throw std::invalid_argument("El codigo no puede estar vacio");
    if (nombre_.empty()) throw std::invalid_argument("El nombre no puede estar vacio");
    if (stock_ < 0) throw std::invalid_argument("El stock inicial no puede ser negativo");
    if (stockMinimo_ < 0) throw std::invalid_argument("El stock minimo no puede ser negativo");
}

void Item::aumentar(int cantidad) {
    if (cantidad <= 0) throw std::invalid_argument("La cantidad debe ser mayor que cero");
    stock_ += cantidad;
}

void Item::disminuir(int cantidad) {
    if (cantidad <= 0) throw std::invalid_argument("La cantidad debe ser mayor que cero");
    if (cantidad > stock_) throw std::runtime_error("Stock insuficiente para " + nombre_);
    stock_ -= cantidad;
}
std::ostream& operator<<(std::ostream& os, const Item& item) {
    os << "[" << item.codigo() << "] " << item.nombre()
       << " (" << item.tipo() << ") | Stock: " << item.stock()
       << "/" << item.stockMinimo() << " | " << item.detalleExtra();
    return os;
}
} // namespace modelo
