#include "controller/InventarioController.h"
#include "model/ServicioInventario.h"
#include "view/VentanaPrincipal.h"

#include <QApplication>
#include <QStringList>
#include <QTimer>

// Uso:
//   ./inventario_app                         -> inicia vacío
//   ./inventario_app --demo                  -> carga datos de ejemplo y ejecuta el flujo
//   ./inventario_app --demo --captura a.png  -> además guarda una captura y termina
int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    modelo::ServicioInventario servicio;            // Modelo (C++ puro)
    InventarioController controlador(servicio);     // Controlador
    VentanaPrincipal ventana(controlador);          // Vista
    ventana.show();

    const QStringList args = app.arguments();
    if (args.contains("--demo")) {
        ventana.simularRegistroItem("P001", "Arroz Costeno 1 kg", 40, 10);
        ventana.simularRegistroItem("P002", "Aceite Primor 1 L", 15, 5);
        ventana.simularRegistroItem("P003", "Leche Gloria 400 g", 24, 12);
        ventana.simularSalida("P001", 8);   // queda 32: sin alerta
        ventana.simularSalida("P003", 14);  // queda 10 <= 12: ALERTA
        ventana.simularSalida("P002", 20);  // stock insuficiente: error controlado

        const int i = args.indexOf("--captura");
        if (i >= 0 && i + 1 < args.size()) {
            const QString archivo = args[i + 1];
            QTimer::singleShot(300, [&ventana, archivo]() {
                ventana.grab().save(archivo);
                QApplication::quit();
            });
        }
    }
    return app.exec();
}
