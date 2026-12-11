# Sistema de Gestión de Inventarios y Alertas de Stock (Bodega)

Proyecto de investigación formativa I – Laboratorio 10, Tecnología de Objetos (EPIS – UNSA).
Prototipo MVC en C++20 + Qt 6 + CMake. Ruta en el repositorio del curso: `teo/lab10/`.

## Incremento funcional
Flujo completo Vista → Controlador → Modelo:
1. Registrar ítem (código, nombre, stock inicial, stock mínimo).
2. Registrar movimiento de salida.
3. Disparar alerta cuando el stock queda en el mínimo o por debajo.

## Requisitos
- Compilador C++20 (GCC 11+, Clang 14+ o MSVC 2022)
- CMake 3.16+
- Qt 6 (módulo Widgets). Probado con Qt 6.4.2 y GCC 13.3 en Ubuntu 24.04.

## Compilar y ejecutar (fuera del árbol, carpeta build)
```bash
cmake -S . -B build
cmake --build build
./build/inventario_app            # inicia vacío
./build/inventario_app --demo     # carga datos de ejemplo y ejecuta el flujo
cd build && ctest --output-on-failure   # pruebas CP01..CP06
```
En Windows con Qt instalado: `cmake -S . -B build -DCMAKE_PREFIX_PATH=C:/Qt/6.x.x/msvc2022_64`
o abrir `CMakeLists.txt` directamente en Qt Creator.

## Estructura
```
src/model/        Modelo en C++ puro (sin Qt): Item, Movimiento, Inventario,
                  FabricaMovimiento (Factory), ServicioInventario (Facade), IObservadorStock
src/controller/   InventarioController: traduce acciones de la vista y avisos del modelo
src/view/         VentanaPrincipal (Qt Widgets): solo presentación
tests/            Pruebas unitarias del modelo (CTest)
docs/diagramas/   Diagramas PlantUML (clases y MVC)
```

## Decisiones de diseño
- El modelo se compila como biblioteca aparte (`inventario_modelo`) que no enlaza Qt: así se garantiza
  que no depende de la vista.
- La vista no incluye cabeceras del modelo; recibe datos ya convertidos (QString) del controlador.
- Las alertas viajan del modelo al controlador mediante la interfaz `IObservadorStock`, y del
  controlador a la vista mediante señales de Qt.

## Ramas sugeridas
`main` (versiones estables), `develop` (integración), `feature/registro-item`,
`feature/salida-alerta`, `docs/protocolo`.

## Licencias
- Código del proyecto: MIT (ver LICENSE).
- Qt 6: LGPLv3 (enlace dinámico, sin modificar Qt).
- No se usan imágenes ni datos de terceros; los productos del modo demo son ficticios.
