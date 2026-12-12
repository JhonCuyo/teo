#pragma once
#include "model/IObservadorStock.h"
#include "model/ServicioInventario.h"
#include <QList>
#include <QObject>
#include <QStringList>

// Controlador: recibe las acciones de la Vista, invoca la fachada del
// Modelo y traduce los resultados a tipos de Qt (QString, señales).
// La Vista nunca incluye cabeceras del Modelo.
class InventarioController : public QObject, public modelo::IObservadorStock {
    Q_OBJECT
public:
    explicit InventarioController(modelo::ServicioInventario& servicio, QObject* parent = nullptr);

    // Filas para la tabla: código, nombre, stock, mínimo, estado
    QList<QStringList> filasInventario() const;
    QStringList codigos() const;

    // IObservadorStock
    void onStockBajo(const modelo::Item& item) override;

public slots:
    void registrarItem(const QString& codigo, const QString& nombre, int stock, int minimo);
    void registrarSalida(const QString& codigo, int cantidad);

signals:
    void inventarioActualizado();
    void alertaStockBajo(const QString& mensaje);
    void operacionExitosa(const QString& mensaje);
    void errorOperacion(const QString& mensaje);

private:
    modelo::ServicioInventario& servicio_;
};
