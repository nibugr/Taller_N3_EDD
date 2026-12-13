#ifndef GRAFO_H
#define GRAFO_H

#include <string>

#include "Articulos.h"

// Clase base de las representaciones del grafo dirigido.
// BFS y DFS se escriben una sola vez usando esta interfaz, y cada
// representación decide cómo encontrar los vecinos de un vértice.
class Grafo {
public:
    virtual ~Grafo() = default;

    virtual void agregarArco(int origen, int destino) = 0;

    // Entrega el siguiente vecino de u, o -1 si no quedan.
    // El cursor parte en 0 y recuerda hasta dónde se avanzó.
    virtual int siguienteVecino(int u, int& cursor) const = 0;

    virtual int cantidadVertices() const = 0;

    // Lee enlaces.txt y agrega cada enlace al grafo
    bool cargar(const std::string& ruta, const Articulos& articulos);
};

#endif
