#include "controller/InventarioController.h"
#include <exception>

InventarioController::InventarioController(modelo::ServicioInventario& servicio, QObject* parent)
    : QObject(parent), servicio_(servicio) {
    servicio_.agregarObservador(this);
}

void InventarioController::registrarItem(const QString& codigo, const QString& nombre,
                                         int stock, int minimo) {
    try {
        servicio_.registrarItem(codigo.trimmed().toStdString(), nombre.trimmed().toStdString(),
                                stock, minimo);
        emit operacionExitosa(QString("Item %1 registrado.").arg(codigo.trimmed()));
        emit inventarioActualizado();
    } catch (const std::exception& e) {
        emit errorOperacion(QString::fromStdString(e.what()));
    }
}

void InventarioController::registrarSalida(const QString& codigo, int cantidad) {
    try {
        servicio_.registrarSalida(codigo.trimmed().toStdString(), cantidad);
        emit operacionExitosa(QString("Salida de %1 unid. de %2 registrada.")
                                  .arg(cantidad).arg(codigo.trimmed()));
        emit inventarioActualizado();
    } catch (const std::exception& e) {
        emit errorOperacion(QString::fromStdString(e.what()));
    }
}

void InventarioController::onStockBajo(const modelo::Item& item) {
    emit alertaStockBajo(QString("ALERTA: %1 (%2) tiene %3 unid.; minimo %4.")
                             .arg(QString::fromStdString(item.nombre()))
                             .arg(QString::fromStdString(item.codigo()))
                             .arg(item.stock())
                             .arg(item.stockMinimo()));
}

QList<QStringList> InventarioController::filasInventario() const {
    QList<QStringList> filas;
    for (const auto& item : servicio_.items()) {
        filas.append({QString::fromStdString(item.codigo()),
                      QString::fromStdString(item.nombre()),
                      QString::number(item.stock()),
                      QString::number(item.stockMinimo()),
                      item.estaBajoMinimo() ? "STOCK BAJO" : "OK"});
    }
    return filas;
}

QStringList InventarioController::codigos() const {
    QStringList lista;
    for (const auto& item : servicio_.items()) lista << QString::fromStdString(item.codigo());
    return lista;
}
