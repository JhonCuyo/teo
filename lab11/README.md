@'
# Sistema de Gestión de Inventarios y Alertas de Stock (Bodega) - Lab 11

Proyecto de Investigación Formativa II – Laboratorio N.º 11 del curso **Tecnología de Objetos** (Escuela Profesional de Ingeniería de Sistemas – UNSA).  
Evolución del prototipo en **C++20** bajo arquitectura **MVC (Modelo–Vista–Controlador)** incorporando Programación Orientada a Objetos avanzada, patrones de diseño, concurrencia segura y experimentación controlada.

## Arquitectura y Características Técnicas
- **Arquitectura MVC desacoplada:** La lógica de negocio (`inventario_modelo`) se compila como biblioteca estática en C++20 puro sin dependencias de Qt, permitiendo ejecutar pruebas unitarias de forma autónoma.
- **POO Avanzada y Gestión Segura de Memoria:**
  - Jerarquía polimórfica (`Item` -> `ItemPerecible`) con destructor virtual y clonación polimórfica.
  - Propiedad exclusiva en memoria dinámica mediante `std::unique_ptr<Item>`.
  - Plantilla genérica `filtrarColeccion` (`FiltroInventario.h`) combinada con expresiones *lambda* para consultas críticas (`itemsBajoMinimo`).
  - Sobrecarga de operadores con significado de dominio (`operator==` y `operator<<`).
- **Patrones de Diseño:**
  - **Factory (`FabricaMovimiento`):** Creación centralizada de movimientos de entrada/salida con IDs correlativos y validación de cantidades.
  - **Facade (`ServicioInventario`):** Interfaz unificada de casos de uso que coordina inventario, fábrica de movimientos y notificaciones.
  - **Observer (`IObservadorStock`):** Notificación desacoplada de alertas cuando el stock alcanza o cae por debajo del umbral mínimo.
- **Concurrencia y Sincronización:**
  - Control de acceso concurrente mediante `std::shared_mutex` (`std::shared_lock` para lecturas paralelas y `std::unique_lock` para escrituras exclusivas).
  - Generación paralela de reportes de auditoría mediante `std::async`.

## Estructura del Repositorio (`lab11/`)
```text
lab11/
├── CMakeLists.txt
├── LICENSE
├── README.md
├── docs/
│   ├── captura_demo.png
│   ├── datos_experimento.csv
│   └── diagramas/
├── scripts/
│   └── analizar_metricas.py
├── src/
│   ├── main.cpp
│   ├── controller/
│   ├── model/
│   └── view/
└── tests/
    ├── test_modelo.cpp
    └── benchmark_concurrencia.cpp
