#include "Buscador.h"

#include <algorithm>
#include <queue>
#include <stack>

namespace {

// Lo que se guarda en la pila de DFS: el vértice y por cuál vecino va
struct Paso {
    int vertice;
    int cursor;
};

}  // namespace

Buscador::Buscador(const Grafo& grafo) : grafo(grafo) {}

std::vector<int> Buscador::bfs(int origen, int destino) const {
    if (origen == destino) {
        return {origen};
    }

    int n = grafo.cantidadVertices();
    std::vector<bool> visitado(n, false);
    std::vector<int> padre(n, -1);
    std::queue<int> pendientes;

    visitado[origen] = true;
    pendientes.push(origen);

    while (!pendientes.empty()) {
        int u = pendientes.front();
        pendientes.pop();

        int cursor = 0;
        int v = grafo.siguienteVecino(u, cursor);
        while (v != -1) {
            if (!visitado[v]) {
                visitado[v] = true;
                padre[v] = u;
                // Se puede cortar al descubrirlo: ningún camino posterior
                // va a ser más corto que este
                if (v == destino) {
                    return reconstruirCamino(padre, origen, destino);
                }
                pendientes.push(v);
            }
            v = grafo.siguienteVecino(u, cursor);
        }
    }
    return {};
}

// DFS con pila propia en vez de recursión. El orden es el mismo que tendría
// la versión recursiva, pero sin riesgo de desbordar la pila del programa.
std::vector<int> Buscador::dfs(int origen, int destino) const {
    if (origen == destino) {
        return {origen};
    }

    int n = grafo.cantidadVertices();
    std::vector<bool> visitado(n, false);
    std::vector<int> padre(n, -1);
    std::stack<Paso> pila;

    visitado[origen] = true;
    pila.push({origen, 0});

    while (!pila.empty()) {
        Paso& actual = pila.top();
        int v = grafo.siguienteVecino(actual.vertice, actual.cursor);

        if (v == -1) {
            pila.pop();  // sin vecinos por revisar, se retrocede
        } else if (!visitado[v]) {
            visitado[v] = true;
            padre[v] = actual.vertice;
            if (v == destino) {
                return reconstruirCamino(padre, origen, destino);
            }
            pila.push({v, 0});  // se baja por v antes de ver los demás
        }
    }
    return {};
}

// Parte en el destino, retrocede de padre en padre y al final invierte
std::vector<int> Buscador::reconstruirCamino(const std::vector<int>& padre,
                                             int origen, int destino) const {
    std::vector<int> camino;
    for (int actual = destino; actual != origen; actual = padre[actual]) {
        camino.push_back(actual);
    }
    camino.push_back(origen);
    std::reverse(camino.begin(), camino.end());
    return camino;
}
