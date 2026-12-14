#include "MatrizAdyacencia.h"

#include <cstddef>

MatrizAdyacencia::MatrizAdyacencia(int n)
    : n(n), celdas(static_cast<std::size_t>(n) * n, 0) {}

void MatrizAdyacencia::agregarArco(int origen, int destino) {
    celdas[static_cast<std::size_t>(origen) * n + destino] = 1;
}

// Aquí el cursor es la columna: hay que revisar la fila completa,
// tenga el artículo muchos enlaces o ninguno
int MatrizAdyacencia::siguienteVecino(int u, int& cursor) const {
    std::size_t inicioFila = static_cast<std::size_t>(u) * n;
    while (cursor < n) {
        int v = cursor++;
        if (celdas[inicioFila + v]) {
            return v;
        }
    }
    return -1;
}

int MatrizAdyacencia::cantidadVertices() const {
    return n;
}
