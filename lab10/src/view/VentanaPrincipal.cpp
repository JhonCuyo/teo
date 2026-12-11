#include "view/VentanaPrincipal.h"
#include "controller/InventarioController.h"

#include <QBrush>
#include <QColor>
#include <QComboBox>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <QSpinBox>
#include <QStatusBar>
#include <QTableWidget>
#include <QVBoxLayout>

VentanaPrincipal::VentanaPrincipal(InventarioController& controlador, QWidget* parent)
    : QMainWindow(parent), controlador_(controlador) {
    setWindowTitle("Inventario y Alertas de Stock - Bodega");

    // --- Formulario: registrar ítem ---
    txtCodigo_ = new QLineEdit;
    txtCodigo_->setPlaceholderText("Ej. P001");
    txtNombre_ = new QLineEdit;
    txtNombre_->setPlaceholderText("Ej. Arroz Costeno 1 kg");
    spnStock_ = new QSpinBox;
    spnStock_->setRange(0, 100000);
    spnMinimo_ = new QSpinBox;
    spnMinimo_->setRange(0, 100000);
    auto* btnItem = new QPushButton("Registrar item");

    auto* formItem = new QFormLayout;
    formItem->addRow("Codigo:", txtCodigo_);
    formItem->addRow("Nombre:", txtNombre_);
    formItem->addRow("Stock inicial:", spnStock_);
    formItem->addRow("Stock minimo:", spnMinimo_);
    formItem->addRow(btnItem);
    auto* grpItem = new QGroupBox("1. Registrar item");
    grpItem->setLayout(formItem);

    // --- Formulario: registrar salida ---
    cmbItemSalida_ = new QComboBox;
    spnCantidad_ = new QSpinBox;
    spnCantidad_->setRange(1, 100000);
    auto* btnSalida = new QPushButton("Registrar salida");

    auto* formSalida = new QFormLayout;
    formSalida->addRow("Item:", cmbItemSalida_);
    formSalida->addRow("Cantidad:", spnCantidad_);
    formSalida->addRow(btnSalida);
    auto* grpSalida = new QGroupBox("2. Registrar salida");
    grpSalida->setLayout(formSalida);

    // --- Tabla e historial de alertas ---
    tabla_ = new QTableWidget(0, 5);
    tabla_->setHorizontalHeaderLabels({"Codigo", "Nombre", "Stock", "Minimo", "Estado"});
    tabla_->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tabla_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    lstAlertas_ = new QListWidget;
    lstAlertas_->setMaximumHeight(90);

    auto* izquierda = new QVBoxLayout;
    izquierda->addWidget(grpItem);
    izquierda->addWidget(grpSalida);
    izquierda->addStretch();

    auto* derecha = new QVBoxLayout;
    derecha->addWidget(new QLabel("Inventario actual"));
    derecha->addWidget(tabla_);
    derecha->addWidget(new QLabel("3. Alertas de stock bajo"));
    derecha->addWidget(lstAlertas_);

    auto* principal = new QHBoxLayout;
    principal->addLayout(izquierda, 1);
    principal->addLayout(derecha, 2);
    auto* central = new QWidget;
    central->setLayout(principal);
    setCentralWidget(central);
    resize(900, 480);

    // --- Conexiones Vista -> Controlador ---
    connect(btnItem, &QPushButton::clicked, this, &VentanaPrincipal::alPulsarRegistrarItem);
    connect(btnSalida, &QPushButton::clicked, this, &VentanaPrincipal::alPulsarRegistrarSalida);

    // --- Conexiones Controlador -> Vista ---
    connect(&controlador_, &InventarioController::inventarioActualizado,
            this, &VentanaPrincipal::refrescarTabla);
    connect(&controlador_, &InventarioController::alertaStockBajo,
            this, &VentanaPrincipal::mostrarAlerta);
    connect(&controlador_, &InventarioController::operacionExitosa, this,
            [this](const QString& m) { statusBar()->showMessage(m, 5000); });
    connect(&controlador_, &InventarioController::errorOperacion, this,
            [this](const QString& m) { statusBar()->showMessage("Error: " + m, 8000); });

    refrescarTabla();
}

void VentanaPrincipal::alPulsarRegistrarItem() {
    controlador_.registrarItem(txtCodigo_->text(), txtNombre_->text(),
                               spnStock_->value(), spnMinimo_->value());
}

void VentanaPrincipal::alPulsarRegistrarSalida() {
    controlador_.registrarSalida(cmbItemSalida_->currentText(), spnCantidad_->value());
}

void VentanaPrincipal::refrescarTabla() {
    const auto filas = controlador_.filasInventario();
    tabla_->setRowCount(filas.size());
    for (int r = 0; r < filas.size(); ++r) {
        const bool bajo = filas[r][4] == "STOCK BAJO";
        for (int c = 0; c < filas[r].size(); ++c) {
            auto* celda = new QTableWidgetItem(filas[r][c]);
            if (bajo) celda->setBackground(QBrush(QColor(255, 205, 205)));
            tabla_->setItem(r, c, celda);
        }
    }
    const QString actual = cmbItemSalida_->currentText();
    cmbItemSalida_->clear();
    cmbItemSalida_->addItems(controlador_.codigos());
    const int idx = cmbItemSalida_->findText(actual);
    if (idx >= 0) cmbItemSalida_->setCurrentIndex(idx);
}

void VentanaPrincipal::mostrarAlerta(const QString& mensaje) {
    auto* fila = new QListWidgetItem(mensaje);
    fila->setForeground(QBrush(QColor(180, 0, 0)));
    lstAlertas_->insertItem(0, fila);
}

void VentanaPrincipal::simularRegistroItem(const QString& codigo, const QString& nombre,
                                           int stock, int minimo) {
    txtCodigo_->setText(codigo);
    txtNombre_->setText(nombre);
    spnStock_->setValue(stock);
    spnMinimo_->setValue(minimo);
    alPulsarRegistrarItem();
}

void VentanaPrincipal::simularSalida(const QString& codigo, int cantidad) {
    cmbItemSalida_->setCurrentText(codigo);
    const int idx = cmbItemSalida_->findText(codigo);
    if (idx >= 0) cmbItemSalida_->setCurrentIndex(idx);
    spnCantidad_->setValue(cantidad);
    alPulsarRegistrarSalida();
}
