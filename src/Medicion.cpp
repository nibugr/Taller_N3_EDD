#include "Medicion.h"

#include <chrono>
#include <iomanip>
#include <iostream>

namespace {

std::string clics(const std::vector<int>& camino) {
    if (camino.empty()) {
        return "sin camino";
    }
    return std::to_string(camino.size() - 1);
}

}  // namespace

Medicion::Medicion(const Articulos& articulos,
                   const std::vector<const Buscador*>& buscadores)
    : articulos(articulos), buscadores(buscadores) {}

void Medicion::ejecutar(const std::vector<Par>& pares) const {
    std::vector<std::string> tablaClics;
    std::vector<std::vector<double>> tablaTiempos;

    for (const Par& par : pares) {
        int origen = articulos.buscarId(par.origen);
        int destino = articulos.buscarId(par.destino);
        if (origen == -1 || destino == -1) {
            std::cerr << "Articulo inexistente en el par " << par.origen
                      << " - " << par.destino << "\n";
            return;
        }

        std::vector<double> tiempos;
        std::vector<int> caminoBfs, caminoDfs;

        // Primero BFS en las tres representaciones y luego DFS,
        // en el mismo orden de columnas que pide la tabla 2
        for (const Buscador* b : buscadores) {
            tiempos.push_back(cronometrar(*b, true, origen, destino, caminoBfs));
        }
        for (const Buscador* b : buscadores) {
            tiempos.push_back(cronometrar(*b, false, origen, destino, caminoDfs));
        }

        tablaClics.push_back(par.origen + " -> " + par.destino +
                             " | BFS: " + clics(caminoBfs) +
                             " | DFS: " + clics(caminoDfs));
        tablaTiempos.push_back(tiempos);
        std::cerr << "Par " << tablaClics.size() << " listo\n";
    }

    std::cout << "\nTabla 1: largo del camino (clics)\n";
    for (std::size_t i = 0; i < tablaClics.size(); i++) {
        std::cout << i + 1 << ". " << tablaClics[i] << "\n";
    }

    std::cout << "\nTabla 2: tiempo promedio en ms\n";
    std::cout << "#   BFS-mat  BFS-ady  BFS-arc  DFS-mat  DFS-ady  DFS-arc\n";
    std::cout << std::fixed << std::setprecision(4);
    for (std::size_t i = 0; i < tablaTiempos.size(); i++) {
        std::cout << std::left << std::setw(3) << i + 1 << std::right;
        for (double ms : tablaTiempos[i]) {
            std::cout << " " << std::setw(8) << ms;
        }
        std::cout << "\n";
    }
}

// Solo se cronometra la búsqueda; los grafos ya están construidos
double Medicion::cronometrar(const Buscador& buscador, bool usarBfs,
                             int origen, int destino,
                             std::vector<int>& camino) const {
    using Reloj = std::chrono::steady_clock;
    double total = 0.0;

    for (int i = 0; i < REPETICIONES; i++) {
        auto inicio = Reloj::now();
        camino = usarBfs ? buscador.bfs(origen, destino)
                         : buscador.dfs(origen, destino);
        auto fin = Reloj::now();
        total += std::chrono::duration<double, std::milli>(fin - inicio).count();
    }
    return total / REPETICIONES;
}
