#pragma once
#include "model/Item.h"
#include "model/Movimiento.h"
#include <map>
#include <memory>
#include <shared_mutex>
#include <vector>

namespace modelo {

class Inventario {
public:
    void registrarItem(const Item& item);
    void registrarItemPolimorfico(std::unique_ptr<Item> item);
    const Item& buscar(const std::string& codigo) const;
    bool existe(const std::string& codigo) const;
    const Item& aplicar(const Movimiento& mov);
    std::vector<Item> listarItems() const;
    std::vector<std::unique_ptr<Item>> clonarItemsPolimorficos() const;
    std::vector<Movimiento> historial() const;

private:
    Item& buscarMutable(const std::string& codigo);
    std::map<std::string, std::unique_ptr<Item>> items_;
    std::vector<Movimiento> historial_;
    mutable std::shared_mutex mutex_;
};

} // namespace modelo
