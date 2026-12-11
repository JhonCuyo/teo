#pragma once
#include <string>

namespace modelo {

// Entidad del dominio: un producto de la bodega.
class Item {
public:
    Item(std::string codigo, std::string nombre, int stock, int stockMinimo);

    const std::string& codigo() const { return codigo_; }
    const std::string& nombre() const { return nombre_; }
    int stock() const { return stock_; }
    int stockMinimo() const { return stockMinimo_; }

    void aumentar(int cantidad);
    void disminuir(int cantidad);          // lanza si no hay stock suficiente
    bool estaBajoMinimo() const { return stock_ <= stockMinimo_; }

private:
    std::string codigo_;
    std::string nombre_;
    int stock_;
    int stockMinimo_;
};

} // namespace modelo
