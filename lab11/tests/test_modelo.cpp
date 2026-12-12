#include "model/ServicioInventario.h"
#include "model/ItemPerecible.h"
#include <functional>
#include <iostream>
#include <sstream>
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
        s.registrarSalida("P003", 5);
        bool sinAlerta = obs.alertas == 0;
        s.registrarSalida("P003", 9);
        return sinAlerta && obs.alertas == 1 && obs.ultimo == "P003";
    });
    caso("CP06", "Factory asigna ids correlativos y valida cantidad", [] {
        FabricaMovimiento f;
        auto a = f.crearSalida("P001", 1);
        auto b = f.crearEntrada("P001", 2);
        return a.id == 1 && b.id == 2 && lanza([&] { f.crearSalida("P001", 0); });
    });
    caso("CP07", "Polimorfismo en ItemPerecible y reporte de auditoria", [] {
        ServicioInventario s;
        s.registrarItemPerecible("PER1", "Yogurt", 10, 5, "2026-12-20");
        std::string rep = s.generarReporteAuditoriaConcurrente(2);
        return rep.find("Perecible") != std::string::npos
            && rep.find("2026-12-20") != std::string::npos;
    });
    caso("CP08", "Filtrado generico con template y lambda (itemsBajoMinimo)", [] {
        ServicioInventario s;
        s.registrarItem("P010", "Azucar", 50, 10);
        s.registrarItem("P011", "Sal", 4, 10);
        auto bajos = s.itemsBajoMinimo();
        return bajos.size() == 1 && bajos[0].codigo() == "P011";
    });
    caso("CP09", "Sobrecarga de operadores == y << en Item", [] {
        Item a("X1", "Fideos", 10, 2);
        Item b("X1", "Fideos Duplicado", 5, 1);
        std::ostringstream oss;
        oss << a;
        return (a == b) && oss.str().find("[X1] Fideos") != std::string::npos;
    });

    std::cout << (fallos == 0 ? "Todas las pruebas pasaron (CP01..CP09).\n" : "Hay pruebas fallidas.\n");
    return fallos == 0 ? 0 : 1;
}
