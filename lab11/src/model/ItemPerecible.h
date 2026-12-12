#pragma once
#include "model/Item.h"
#include <string>
#include <utility>

namespace modelo {

class ItemPerecible : public Item {
public:
    ItemPerecible(std::string codigo, std::string nombre, int stock,
                  int stockMinimo, std::string fechaVencimiento)
        : Item(std::move(codigo), std::move(nombre), stock, stockMinimo),
          fechaVencimiento_(std::move(fechaVencimiento)) {}

    const std::string& fechaVencimiento() const { return fechaVencimiento_; }

    std::string tipo() const override { return "Perecible"; }
    std::string detalleExtra() const override {
        return "Vence: " + fechaVencimiento_;
    }
    std::unique_ptr<Item> clonar() const override {
        return std::make_unique<ItemPerecible>(*this);
    }

private:
    std::string fechaVencimiento_;
};

} // namespace modelo
