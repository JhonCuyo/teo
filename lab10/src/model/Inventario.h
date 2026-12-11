#pragma once
#include "model/Item.h"
#include "model/Movimiento.h"
#include <map>
#include <vector>

namespace modelo {

// Agregado que mantiene los ítems y el historial de movimientos.
class Inventario {
public:
    void registrarItem(const Item& item);          // lanza si el código ya existe
    const Item& buscar(const std::string& codigo) const;
    bool existe(const std::string& codigo) const;
    const Item& aplicar(const Movimiento& mov);    // actualiza stock y guarda historial
    std::vector<Item> listarItems() const;
    const std::vector<Movimiento>& historial() const { return historial_; }

private:
    Item& buscarMutable(const std::string& codigo);
    std::map<std::string, Item> items_;
    std::vector<Movimiento> historial_;
};

} // namespace modelo
