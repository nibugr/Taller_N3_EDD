#include "Consola.h"

#include <algorithm>
#include <iostream>

Consola::Consola(const Articulos& articulos, const Buscador& buscador)
    : articulos(articulos), buscador(buscador) {}

void Consola::ejecutar() const {
    std::cout << "Escribe \"salir\" para terminar.\n";

    int origen = 0;
    int destino = 0;
    while (pedirArticulo("\nOrigen:  ", origen) &&
           pedirArticulo("Destino: ", destino)) {
        std::cout << "\n";
        mostrarCamino("BFS", buscador.bfs(origen, destino));
        mostrarCamino("DFS", buscador.dfs(origen, destino));
    }
}

// Repite la pregunta hasta recibir un artículo que exista.
// Devuelve false si el usuario quiere salir.
bool Consola::pedirArticulo(const std::string& etiqueta, int& id) const {
    std::string texto;
    while (true) {
        std::cout << etiqueta;
        if (!std::getline(std::cin, texto) || texto == "salir") {
            return false;
        }
        if (!texto.empty() && texto.back() == '\r') {
            texto.pop_back();
        }
        // Permite escribir "Isaac Newton" en vez de "Isaac_Newton"
        std::replace(texto.begin(), texto.end(), ' ', '_');

        id = articulos.buscarId(texto);
        if (id != -1) {
            return true;
        }
        std::cout << "Ese articulo no existe (ojo con las mayusculas).\n";
    }
}

void Consola::mostrarCamino(const std::string& algoritmo,
                            const std::vector<int>& camino) const {
    if (camino.empty()) {
        std::cout << algoritmo << ": no existe un camino\n";
        return;
    }

    // Un camino de k artículos tiene k - 1 clics
    std::cout << algoritmo << " (" << camino.size() - 1 << " clics): ";
    for (std::size_t i = 0; i < camino.size(); i++) {
        if (i > 0) {
            std::cout << " -> ";
        }
        std::cout << articulos.nombre(camino[i]);
    }
    std::cout << "\n";
}
