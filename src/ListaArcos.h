#ifndef LISTA_ARCOS_H
#define LISTA_ARCOS_H

#include <vector>

#include "Grafo.h"

struct Arco {
    int origen;
    int destino;
};

// Guarda todos los enlaces en un único vector, sin índice por vértice
class ListaArcos : public Grafo {
public:
    explicit ListaArcos(int n);

    void agregarArco(int origen, int destino) override;
    int siguienteVecino(int u, int& cursor) const override;
    int cantidadVertices() const override;

private:
    int n;
    std::vector<Arco> arcos;
};

#endif
