#ifndef CONSOLA_H
#define CONSOLA_H

#include <string>
#include <vector>

#include "Articulos.h"
#include "Buscador.h"

// Pide pares de artículos al usuario y muestra los caminos encontrados
class Consola {
public:
    Consola(const Articulos& articulos, const Buscador& buscador);

    void ejecutar() const;

private:
    const Articulos& articulos;
    const Buscador& buscador;

    bool pedirArticulo(const std::string& etiqueta, int& id) const;
    void mostrarCamino(const std::string& algoritmo,
                       const std::vector<int>& camino) const;
};

#endif
