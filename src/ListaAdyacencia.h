#ifndef LISTA_ADYACENCIA_H
#define LISTA_ADYACENCIA_H

#include <vector>

#include "Grafo.h"

// Para cada vértice guarda solo los vértices a los que apunta
class ListaAdyacencia : public Grafo {
public:
    explicit ListaAdyacencia(int n);

    void agregarArco(int origen, int destino) override;
    int siguienteVecino(int u, int& cursor) const override;
    int cantidadVertices() const override;

private:
    std::vector<std::vector<int>> vecinos;
};

#endif
