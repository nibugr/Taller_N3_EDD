#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "Articulos.h"
#include "Buscador.h"
#include "Consola.h"
#include "ListaAdyacencia.h"
#include "ListaArcos.h"
#include "MatrizAdyacencia.h"
#include "Medicion.h"

namespace {

const std::string RUTA_ARTICULOS = "data/articulos.txt";
const std::string RUTA_ENLACES = "data/enlaces.txt";

// Crea la representación pedida; devuelve nullptr si el nombre no existe
std::unique_ptr<Grafo> crearGrafo(const std::string& tipo, int n) {
    if (tipo == "matriz") return std::make_unique<MatrizAdyacencia>(n);
    if (tipo == "lista") return std::make_unique<ListaAdyacencia>(n);
    if (tipo == "arcos") return std::make_unique<ListaArcos>(n);
    return nullptr;
}

// Construye las tres representaciones y mide los pares del enunciado.
// El par 11 es el que elige el equipo.
int medir(const Articulos& articulos, const Par& parLibre) {
    std::vector<Par> pares = {
        {"Isaac_Newton", "The_Simpsons"},
        {"Easter_Island", "Star_Wars"},
        {"Linux", "Toy_Story"},
        {"Toy_Story", "Linux"},
        {"Google", "Vampire"},
        {"Vampire", "Google"},
        {"Scheme_programming_language", "Black_panther"},
        {"Guitar", "AC_DC"},
        {"Color_Graphics_Adapter", "Computer"},
        {"Chile", "Chile"},
    };
    pares.push_back(parLibre);

    int n = articulos.cantidad();
    MatrizAdyacencia matriz(n);
    ListaAdyacencia lista(n);
    ListaArcos arcos(n);
    if (!matriz.cargar(RUTA_ENLACES, articulos) ||
        !lista.cargar(RUTA_ENLACES, articulos) ||
        !arcos.cargar(RUTA_ENLACES, articulos)) {
        std::cerr << "No se pudo abrir " << RUTA_ENLACES << "\n";
        return 1;
    }

    Buscador enMatriz(matriz);
    Buscador enLista(lista);
    Buscador enArcos(arcos);
    Medicion medicion(articulos, {&enMatriz, &enLista, &enArcos});
    medicion.ejecutar(pares);
    return 0;
}

}  // namespace

int main(int argc, char* argv[]) {
    std::string modo = argc > 1 ? argv[1] : "lista";

    Articulos articulos;
    if (!articulos.cargar(RUTA_ARTICULOS)) {
        std::cerr << "No se pudo abrir " << RUTA_ARTICULOS << "\n";
        return 1;
    }

    if (modo == "medir") {
        if (argc != 4) {
            std::cerr << "Uso: wiki medir <origen_par_11> <destino_par_11>\n";
            return 1;
        }
        return medir(articulos, {argv[2], argv[3]});
    }

    // Referencia para la tabla de memoria: el programa sin ningún grafo
    if (modo == "ninguno") {
        std::cout << "Sin grafo construido. Presiona Enter para salir.\n";
        std::cin.get();
        return 0;
    }

    std::unique_ptr<Grafo> grafo = crearGrafo(modo, articulos.cantidad());
    if (!grafo) {
        std::cerr << "Uso: wiki [matriz | lista | arcos | ninguno | medir]\n";
        return 1;
    }
    if (!grafo->cargar(RUTA_ENLACES, articulos)) {
        std::cerr << "No se pudo abrir " << RUTA_ENLACES << "\n";
        return 1;
    }

    std::cout << "Representacion en uso: " << modo << "\n";
    Buscador buscador(*grafo);
    Consola consola(articulos, buscador);
    consola.ejecutar();
    return 0;
}
