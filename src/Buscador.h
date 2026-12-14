#ifndef BUSCADOR_H
#define BUSCADOR_H

#include <vector>

#include "Grafo.h"

// Ejecuta las búsquedas sobre cualquier representación del grafo.
// Cada búsqueda devuelve los ids del camino, desde el origen hasta el
// destino. Si no hay camino, el vector queda vacío.
class Buscador {
public:
    explicit Buscador(const Grafo& grafo);

    std::vector<int> bfs(int origen, int destino) const;
    std::vector<int> dfs(int origen, int destino) const;

private:
    const Grafo& grafo;

    std::vector<int> reconstruirCamino(const std::vector<int>& padre,
                                       int origen, int destino) const;
};

#endif
