#pragma once
#include <QMainWindow>

class InventarioController;
class QComboBox;
class QLineEdit;
class QListWidget;
class QSpinBox;
class QTableWidget;

// Vista: solo captura datos y muestra resultados. No contiene reglas de
// negocio ni conoce las clases del Modelo; habla únicamente con el Controlador.
class VentanaPrincipal : public QMainWindow {
    Q_OBJECT
public:
    explicit VentanaPrincipal(InventarioController& controlador, QWidget* parent = nullptr);

    // Usado por el modo demostración para simular la interacción del usuario
    void simularRegistroItem(const QString& codigo, const QString& nombre, int stock, int minimo);
    void simularSalida(const QString& codigo, int cantidad);

private slots:
    void alPulsarRegistrarItem();
    void alPulsarRegistrarSalida();
    void refrescarTabla();
    void mostrarAlerta(const QString& mensaje);

private:
    InventarioController& controlador_;
    QLineEdit* txtCodigo_;
    QLineEdit* txtNombre_;
    QSpinBox* spnStock_;
    QSpinBox* spnMinimo_;
    QComboBox* cmbItemSalida_;
    QSpinBox* spnCantidad_;
    QTableWidget* tabla_;
    QListWidget* lstAlertas_;
};
