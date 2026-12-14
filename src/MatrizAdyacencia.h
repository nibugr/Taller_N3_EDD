#ifndef MATRIZ_ADYACENCIA_H
#define MATRIZ_ADYACENCIA_H

#include <vector>

#include "Grafo.h"

// Matriz de n x n guardada en un solo arreglo (fila tras fila).
// La celda (u, v) vale 1 si existe el enlace u -> v.
class MatrizAdyacencia : public Grafo {
public:
    explicit MatrizAdyacencia(int n);

    void agregarArco(int origen, int destino) override;
    int siguienteVecino(int u, int& cursor) const override;
    int cantidadVertices() const override;

private:
    int n;
    std::vector<char> celdas;  // char = 1 byte por celda
};

#endif
