#include <iostream>
#include <memory>
#include <string>

#include "Articulos.h"
#include "Buscador.h"
#include "Consola.h"
#include "ListaAdyacencia.h"
#include "ListaArcos.h"
#include "MatrizAdyacencia.h"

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

}  // namespace

int main(int argc, char* argv[]) {
    std::string modo = argc > 1 ? argv[1] : "lista";

    Articulos articulos;
    if (!articulos.cargar(RUTA_ARTICULOS)) {
        std::cerr << "No se pudo abrir " << RUTA_ARTICULOS << "\n";
        return 1;
    }

    // Referencia para la tabla de memoria: el programa sin ningún grafo
    if (modo == "ninguno") {
        std::cout << "Sin grafo construido. Presiona Enter para salir.\n";
        std::cin.get();
        return 0;
    }

    std::unique_ptr<Grafo> grafo = crearGrafo(modo, articulos.cantidad());
    if (!grafo) {
        std::cerr << "Uso: wiki [matriz | lista | arcos | ninguno]\n";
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
