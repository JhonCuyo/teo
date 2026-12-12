#include "model/ServicioInventario.h"
#include "model/ItemPerecible.h"
#include "model/FiltroInventario.h"
#include <future>
#include <sstream>

namespace modelo {

void ServicioInventario::registrarItem(const std::string& codigo, const std::string& nombre,
                                       int stockInicial, int stockMinimo) {
    inventario_.registrarItem(Item(codigo, nombre, stockInicial, stockMinimo));
    verificarAlerta(inventario_.buscar(codigo));
}

void ServicioInventario::registrarEntrada(const std::string& codigo, int cantidad) {
    inventario_.aplicar(fabrica_.crearEntrada(codigo, cantidad));
}

void ServicioInventario::registrarSalida(const std::string& codigo, int cantidad) {
    const Item& item = inventario_.aplicar(fabrica_.crearSalida(codigo, cantidad));
    verificarAlerta(item);
}

void ServicioInventario::agregarObservador(IObservadorStock* observador) {
    if (observador) observadores_.push_back(observador);
}

void ServicioInventario::verificarAlerta(const Item& item) {
    if (!item.estaBajoMinimo()) return;
    for (auto* obs : observadores_) obs->onStockBajo(item);
}

void ServicioInventario::registrarItemPerecible(const std::string& codigo,
                                                const std::string& nombre,
                                                int stockInicial, int stockMinimo,
                                                const std::string& fechaVencimiento) {
    auto item = std::make_unique<ItemPerecible>(codigo, nombre, stockInicial,
                                                stockMinimo, fechaVencimiento);
    const Item& ref = *item;
    inventario_.registrarItemPolimorfico(std::move(item));
    verificarAlerta(ref);
}

std::vector<Item> ServicioInventario::itemsBajoMinimo() const {
    auto todos = inventario_.listarItems();
    return filtrarColeccion(todos, [](const Item& it) {
        return it.estaBajoMinimo();
    });
}

std::string ServicioInventario::generarReporteAuditoriaConcurrente(int hilos) const {
    auto snapshot = inventario_.clonarItemsPolimorficos();
    if (snapshot.empty()) return "Inventario vacio.";

    const size_t total = snapshot.size();
    const size_t bloque = (total + hilos - 1) / hilos;
    std::vector<std::future<std::string>> futuros;

    for (int h = 0; h < hilos; ++h) {
        size_t inicio = h * bloque;
        if (inicio >= total) break;
        size_t fin = std::min(inicio + bloque, total);

        futuros.push_back(std::async(std::launch::async, [&snapshot, inicio, fin]() {
            std::ostringstream oss;
            for (size_t i = inicio; i < fin; ++i) {
                oss << *snapshot[i] << "\n";
            }
            return oss.str();
        }));
    }

    std::ostringstream reporteFinal;
    for (auto& f : futuros) {
        reporteFinal << f.get();
    }
    return reporteFinal.str();
}

} // namespace modelo
