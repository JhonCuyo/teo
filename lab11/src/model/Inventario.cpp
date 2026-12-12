#include "model/Inventario.h"
#include <mutex>
#include <stdexcept>

namespace modelo {

void Inventario::registrarItem(const Item& item) {
    registrarItemPolimorfico(item.clonar());
}

void Inventario::registrarItemPolimorfico(std::unique_ptr<Item> item) {
    if (!item) {
        throw std::invalid_argument("El item no puede ser nulo.");
    }
    std::unique_lock lock(mutex_);
    const std::string codigo = item->codigo();
    if (items_.contains(codigo)) {
        throw std::runtime_error("Ya existe un item con el codigo: " + codigo);
    }
    items_.emplace(codigo, std::move(item));
}

const Item& Inventario::buscar(const std::string& codigo) const {
    std::shared_lock lock(mutex_);
    auto it = items_.find(codigo);
    if (it == items_.end()) {
        throw std::out_of_range("Item no encontrado: " + codigo);
    }
    return *(it->second);
}

bool Inventario::existe(const std::string& codigo) const {
    std::shared_lock lock(mutex_);
    return items_.contains(codigo);
}

Item& Inventario::buscarMutable(const std::string& codigo) {
    auto it = items_.find(codigo);
    if (it == items_.end()) {
        throw std::out_of_range("Item no encontrado: " + codigo);
    }
    return *(it->second);
}

const Item& Inventario::aplicar(const Movimiento& mov) {
    std::unique_lock lock(mutex_);
    Item& item = buscarMutable(mov.codigoItem);
    if (mov.tipo == TipoMovimiento::Entrada) {
        item.aumentar(mov.cantidad);
    } else {
        item.disminuir(mov.cantidad);
    }
    historial_.push_back(mov);
    return item;
}

std::vector<Item> Inventario::listarItems() const {
    std::shared_lock lock(mutex_);
    std::vector<Item> lista;
    lista.reserve(items_.size());
    for (const auto& [codigo, ptr] : items_) {
        lista.push_back(*ptr);
    }
    return lista;
}

std::vector<std::unique_ptr<Item>> Inventario::clonarItemsPolimorficos() const {
    std::shared_lock lock(mutex_);
    std::vector<std::unique_ptr<Item>> lista;
    lista.reserve(items_.size());
    for (const auto& [codigo, ptr] : items_) {
        lista.push_back(ptr->clonar());
    }
    return lista;
}

std::vector<Movimiento> Inventario::historial() const {
    std::shared_lock lock(mutex_);
    return historial_;
}

} // namespace modelo
