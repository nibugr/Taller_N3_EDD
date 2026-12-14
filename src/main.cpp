#include <iostream>

#include "Articulos.h"
#include "Buscador.h"
#include "ListaAdyacencia.h"

int main() {
    Articulos articulos;
    if (!articulos.cargar("data/articulos.txt")) {
        std::cerr << "No se pudo abrir data/articulos.txt\n";
        return 1;
    }

    ListaAdyacencia grafo(articulos.cantidad());
    if (!grafo.cargar("data/enlaces.txt", articulos)) {
        std::cerr << "No se pudo abrir data/enlaces.txt\n";
        return 1;
    }

    // Prueba rápida con el ejemplo del enunciado
    int origen = articulos.buscarId("Tyrannosaurus");
    int destino = articulos.buscarId("Batman");

    Buscador buscador(grafo);
    for (int id : buscador.bfs(origen, destino)) {
        std::cout << articulos.nombre(id) << "\n";
    }
    return 0;
}
