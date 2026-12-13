#include <iostream>

#include "Articulos.h"

int main() {
    Articulos articulos;
    if (!articulos.cargar("data/articulos.txt")) {
        std::cerr << "No se pudo abrir data/articulos.txt\n";
        return 1;
    }

    std::cout << "Articulos leidos: " << articulos.cantidad() << "\n";
    return 0;
}
