#include "Grafo.h"

#include <fstream>

bool Grafo::cargar(const std::string& ruta, const Articulos& articulos) {
    std::ifstream archivo(ruta);
    if (!archivo) {
        return false;
    }

    // Se agrega cada enlace apenas se lee, sin guardar una copia aparte,
    // para no inflar la memoria que medimos después
    std::string origen, destino;
    while (archivo >> origen >> destino) {
        int u = articulos.buscarId(origen);
        int v = articulos.buscarId(destino);
        if (u != -1 && v != -1) {
            agregarArco(u, v);
        }
    }
    return true;
}
