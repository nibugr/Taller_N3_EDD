#include "Articulos.h"

#include <fstream>

bool Articulos::cargar(const std::string& ruta) {
    std::ifstream archivo(ruta);
    if (!archivo) {
        return false;
    }

    std::string linea;
    while (std::getline(archivo, linea)) {
        // En Windows las líneas pueden terminar en \r
        if (!linea.empty() && linea.back() == '\r') {
            linea.pop_back();
        }
        if (linea.empty()) {
            continue;
        }
        ids[linea] = static_cast<int>(nombres.size());
        nombres.push_back(linea);
    }
    return true;
}

int Articulos::buscarId(const std::string& nombre) const {
    auto it = ids.find(nombre);
    if (it == ids.end()) {
        return -1;
    }
    return it->second;
}

const std::string& Articulos::nombre(int id) const {
    return nombres[id];
}

int Articulos::cantidad() const {
    return static_cast<int>(nombres.size());
}
