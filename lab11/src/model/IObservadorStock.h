#pragma once
#include "model/Item.h"

namespace modelo {

// Interfaz que permite al modelo avisar de un stock bajo
// sin conocer quién escucha (desacopla el modelo de la vista).
class IObservadorStock {
public:
    virtual ~IObservadorStock() = default;
    virtual void onStockBajo(const Item& item) = 0;
};

} // namespace modelo
