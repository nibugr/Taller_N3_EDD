#include "ListaAdyacencia.h"

ListaAdyacencia::ListaAdyacencia(int n) : vecinos(n) {}

void ListaAdyacencia::agregarArco(int origen, int destino) {
    vecinos[origen].push_back(destino);
}

int ListaAdyacencia::siguienteVecino(int u, int& cursor) const {
    if (cursor >= static_cast<int>(vecinos[u].size())) {
        return -1;
    }
    return vecinos[u][cursor++];
}

int ListaAdyacencia::cantidadVertices() const {
    return static_cast<int>(vecinos.size());
}
