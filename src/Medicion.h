#ifndef MEDICION_H
#define MEDICION_H

#include <string>
#include <vector>

#include "Articulos.h"
#include "Buscador.h"

struct Par {
    std::string origen;
    std::string destino;
};

// Genera las tablas 1 (clics) y 2 (tiempos) del informe.
// Recibe los buscadores en el orden: matriz, lista, arcos.
class Medicion {
public:
    Medicion(const Articulos& articulos,
             const std::vector<const Buscador*>& buscadores);

    void ejecutar(const std::vector<Par>& pares) const;

private:
    static const int REPETICIONES = 10;

    const Articulos& articulos;
    std::vector<const Buscador*> buscadores;

    // Promedio en milisegundos. Deja en camino el último resultado.
    double cronometrar(const Buscador& buscador, bool usarBfs,
                       int origen, int destino, std::vector<int>& camino) const;
};

#endif
