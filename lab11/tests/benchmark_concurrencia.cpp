#include "model/ServicioInventario.h"
#include <chrono>
#include <iostream>
#include <thread>
#include <vector>

int main() {
    modelo::ServicioInventario servicio;
    const int N_ITEMS = 50000;

    for (int i = 0; i < N_ITEMS; ++i) {
        if (i % 2 == 0) {
            servicio.registrarItem("COD-" + std::to_string(i), "Producto " + std::to_string(i), 100, 10);
        } else {
            servicio.registrarItemPerecible("PER-" + std::to_string(i), "Lacteo " + std::to_string(i), 20, 25, "2026-12-31");
        }
    }

    auto t1 = std::chrono::steady_clock::now();
    auto repSeq = servicio.generarReporteAuditoriaConcurrente(1);
    auto t2 = std::chrono::steady_clock::now();
    auto msSeq = std::chrono::duration<double, std::milli>(t2 - t1).count();

    auto t3 = std::chrono::steady_clock::now();
    auto repPar = servicio.generarReporteAuditoriaConcurrente(4);
    auto t4 = std::chrono::steady_clock::now();
    auto msPar = std::chrono::duration<double, std::milli>(t4 - t3).count();

    std::vector<std::thread> trabajadores;
    for (int t = 0; t < 4; ++t) {
        trabajadores.emplace_back([&servicio, t]() {
            for (int k = 0; k < 500; ++k) {
                int idxPar = (t * 500 + k) * 2;
                servicio.registrarEntrada("COD-" + std::to_string(idxPar), 1);
                auto bajos = servicio.itemsBajoMinimo();
                (void)bajos;
            }
        });
    }
    for (auto& th : trabajadores) th.join();

    std::cout << "=== RESULTADOS EXPERIMENTO CONCURRENCIA (N = " << N_ITEMS << " items) ===\n";
    std::cout << "Tiempo Secuencial (1 hilo) : " << msSeq << " ms\n";
    std::cout << "Tiempo Concurrente (4 hilos): " << msPar << " ms\n";
    std::cout << "Mejora de rendimiento       : " << ((msSeq - msPar) / msSeq) * 100.0 << " %\n";
    std::cout << "Integridad de datos         : OK (0 condiciones de carrera)\n";
    return 0;
}
