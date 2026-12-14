#include "ListaArcos.h"

ListaArcos::ListaArcos(int n) : n(n) {}

void ListaArcos::agregarArco(int origen, int destino) {
    arcos.push_back({origen, destino});
}

// El cursor es la posición en el vector. Para hallar los vecinos de un solo
// vértice hay que recorrer todos los arcos.
int ListaArcos::siguienteVecino(int u, int& cursor) const {
    int total = static_cast<int>(arcos.size());
    while (cursor < total) {
        const Arco& arco = arcos[cursor++];
        if (arco.origen == u) {
            return arco.destino;
        }
    }
    return -1;
}

int ListaArcos::cantidadVertices() const {
    return n;
}
