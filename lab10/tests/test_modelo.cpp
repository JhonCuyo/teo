// Pruebas unitarias del Modelo (sin Qt). Ejecutar con: ctest --output-on-failure
#include "model/ServicioInventario.h"
#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>

using namespace modelo;

struct ObservadorPrueba : IObservadorStock {
    int alertas = 0;
    std::string ultimo;
    void onStockBajo(const Item& item) override { ++alertas; ultimo = item.codigo(); }
};

static int fallos = 0;
static void caso(const std::string& id, const std::string& desc, const std::function<bool()>& f) {
    bool ok = false;
    try { ok = f(); } catch (...) { ok = false; }
    std::cout << (ok ? "[OK]    " : "[FALLA] ") << id << " - " << desc << '\n';
    if (!ok) ++fallos;
}
static bool lanza(const std::function<void()>& f) {
    try { f(); } catch (const std::exception&) { return true; }
    return false;
}

int main() {
    caso("CP01", "Registrar item valido", [] {
        ServicioInventario s;
        s.registrarItem("P001", "Arroz", 40, 10);
        return s.items().size() == 1 && s.items()[0].stock() == 40;
    });
    caso("CP02", "Rechazar codigo duplicado o datos invalidos", [] {
        ServicioInventario s;
        s.registrarItem("P001", "Arroz", 40, 10);
        return lanza([&] { s.registrarItem("P001", "Otro", 5, 1); })
            && lanza([&] { s.registrarItem("", "Sin codigo", 5, 1); })
            && lanza([&] { s.registrarItem("P009", "Negativo", -1, 1); });
    });
    caso("CP03", "Salida valida descuenta stock y queda en historial", [] {
        ServicioInventario s;
        s.registrarItem("P001", "Arroz", 40, 10);
        s.registrarSalida("P001", 8);
        return s.items()[0].stock() == 32 && s.historial().size() == 1;
    });
    caso("CP04", "Salida mayor al stock se rechaza sin alterar datos", [] {
        ServicioInventario s;
        s.registrarItem("P002", "Aceite", 15, 5);
        bool rechazada = lanza([&] { s.registrarSalida("P002", 20); });
        return rechazada && s.items()[0].stock() == 15 && s.historial().empty();
    });
    caso("CP05", "Alerta cuando el stock llega al minimo o menos", [] {
        ServicioInventario s;
        ObservadorPrueba obs;
        s.agregarObservador(&obs);
        s.registrarItem("P003", "Leche", 24, 12);
        s.registrarSalida("P003", 5);    // 19 > 12: sin alerta
        bool sinAlerta = obs.alertas == 0;
        s.registrarSalida("P003", 9);    // 10 <= 12: alerta
        return sinAlerta && obs.alertas == 1 && obs.ultimo == "P003";
    });
    caso("CP06", "Factory asigna ids correlativos y valida cantidad", [] {
        FabricaMovimiento f;
        auto a = f.crearSalida("P001", 1);
        auto b = f.crearEntrada("P001", 2);
        return a.id == 1 && b.id == 2 && lanza([&] { f.crearSalida("P001", 0); });
    });

    std::cout << (fallos == 0 ? "Todas las pruebas pasaron.\n" : "Hay pruebas fallidas.\n");
    return fallos == 0 ? 0 : 1;
}
