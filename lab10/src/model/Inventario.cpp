#include "model/Inventario.h"
#include <stdexcept>

namespace modelo {

void Inventario::registrarItem(const Item& item) {
    if (existe(item.codigo()))
        throw std::invalid_argument("Ya existe un item con el codigo " + item.codigo());
    items_.emplace(item.codigo(), item);
}

bool Inventario::existe(const std::string& codigo) const {
    return items_.contains(codigo);
}

const Item& Inventario::buscar(const std::string& codigo) const {
    auto it = items_.find(codigo);
    if (it == items_.end()) throw std::invalid_argument("No existe el item " + codigo);
    return it->second;
}

Item& Inventario::buscarMutable(const std::string& codigo) {
    auto it = items_.find(codigo);
    if (it == items_.end()) throw std::invalid_argument("No existe el item " + codigo);
    return it->second;
}

const Item& Inventario::aplicar(const Movimiento& mov) {
    Item& item = buscarMutable(mov.codigoItem);
    if (mov.tipo == TipoMovimiento::Entrada) item.aumentar(mov.cantidad);
    else item.disminuir(mov.cantidad);
    historial_.push_back(mov);   // solo se guarda si el movimiento fue válido
    return item;
}

std::vector<Item> Inventario::listarItems() const {
    std::vector<Item> lista;
    lista.reserve(items_.size());
    for (const auto& [codigo, item] : items_) lista.push_back(item);
    return lista;
}

} // namespace modelo
