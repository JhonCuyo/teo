#pragma once
#include <string>
#include <ostream>
#include <memory>

namespace modelo {

class Item {
public:
    Item(std::string codigo, std::string nombre, int stock, int stockMinimo);
    virtual ~Item() = default;

    const std::string& codigo() const { return codigo_; }
    const std::string& nombre() const { return nombre_; }
    int stock() const { return stock_; }
    int stockMinimo() const { return stockMinimo_; }

    void aumentar(int cantidad);
    void disminuir(int cantidad);
    bool estaBajoMinimo() const { return stock_ <= stockMinimo_; }

    virtual std::string tipo() const { return "Estandar"; }
    virtual std::string detalleExtra() const { return "Sin fecha de caducidad"; }
    virtual std::unique_ptr<Item> clonar() const {
        return std::make_unique<Item>(*this);
    }

    bool operator==(const Item& otro) const { return codigo_ == otro.codigo_; }
    friend std::ostream& operator<<(std::ostream& os, const Item& item);

private:
    std::string codigo_;
    std::string nombre_;
    int stock_;
    int stockMinimo_;
};

} // namespace modelo
