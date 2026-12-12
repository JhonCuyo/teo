#pragma once
#include "model/FabricaMovimiento.h"
#include "model/IObservadorStock.h"
#include "model/Inventario.h"
#include <string>
#include <vector>

namespace modelo {

class ServicioInventario {
public:
    void registrarItem(const std::string& codigo, const std::string& nombre,
                       int stockInicial, int stockMinimo);
    void registrarItemPerecible(const std::string& codigo, const std::string& nombre,
                                int stockInicial, int stockMinimo,
                                const std::string& fechaVencimiento);
    void registrarEntrada(const std::string& codigo, int cantidad);
    void registrarSalida(const std::string& codigo, int cantidad);

    void agregarObservador(IObservadorStock* observador);
    std::vector<Item> items() const { return inventario_.listarItems(); }
    std::vector<Item> itemsBajoMinimo() const;
    std::string generarReporteAuditoriaConcurrente(int hilos = 4) const;
    std::vector<Movimiento> historial() const { return inventario_.historial(); }

private:
    void verificarAlerta(const Item& item);
    Inventario inventario_;
    FabricaMovimiento fabrica_;
    std::vector<IObservadorStock*> observadores_;
};

} // namespace modelo
