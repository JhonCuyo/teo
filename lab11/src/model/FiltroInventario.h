#pragma once
#include <vector>

namespace modelo {

template <typename Contenedor, typename Predicado>
auto filtrarColeccion(const Contenedor& origen, Predicado pred) {
    std::vector<typename Contenedor::value_type> resultado;
    for (const auto& elem : origen) {
        if (pred(elem)) {
            resultado.push_back(elem);
        }
    }
    return resultado;
}

} // namespace modelo
