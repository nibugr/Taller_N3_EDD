#ifndef ARTICULOS_H
#define ARTICULOS_H

#include <string>
#include <unordered_map>
#include <vector>

// Guarda los nombres de los artículos y les asigna un número (0, 1, 2...).
// Los grafos trabajan solo con esos números, así no comparan strings al buscar.
class Articulos {
public:
    bool cargar(const std::string& ruta);

    // Devuelve -1 si el artículo no existe
    int buscarId(const std::string& nombre) const;

    const std::string& nombre(int id) const;
    int cantidad() const;

private:
    std::vector<std::string> nombres;          // id -> nombre
    std::unordered_map<std::string, int> ids;  // nombre -> id
};

#endif
