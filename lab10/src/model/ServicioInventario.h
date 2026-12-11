#pragma once
#include "model/FabricaMovimiento.h"
#include "model/IObservadorStock.h"
#include "model/Inventario.h"
#include <vector>

namespace modelo {

// Patrón estructural: Facade.
// Ofrece una interfaz única y simple para los casos de uso; oculta la
// coordinación entre Inventario, FabricaMovimiento y los observadores.
class ServicioInventario {
public:
    void registrarItem(const std::string& codigo, const std::string& nombre,
                       int stockInicial, int stockMinimo);
    void registrarEntrada(const std::string& codigo, int cantidad);
    void registrarSalida(const std::string& codigo, int cantidad);

    void agregarObservador(IObservadorStock* observador);
    std::vector<Item> items() const { return inventario_.listarItems(); }
    const std::vector<Movimiento>& historial() const { return inventario_.historial(); }

private:
    void verificarAlerta(const Item& item);
    Inventario inventario_;
    FabricaMovimiento fabrica_;
    std::vector<IObservadorStock*> observadores_;
};

} // namespace modelo
