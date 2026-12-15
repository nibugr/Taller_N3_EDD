# Taller 3: Red de artículos de Wikipedia

Estructuras de Datos, segundo semestre 2026.

## Resumen

El programa arma el grafo dirigido de enlaces entre 4.604 artículos de
Wikipedia (119.882 enlaces) y busca caminos entre dos artículos con BFS y DFS.
El grafo se puede guardar de tres formas: matriz de adyacencia, lista de
adyacencia o lista de arcos.

Las tres heredan de `Grafo` e implementan `siguienteVecino`, así que BFS y DFS
están escritos una sola vez y funcionan con cualquiera. Las tres entregan los
vecinos en el mismo orden (el de los datos), por lo que los caminos coinciden
y solo cambian el tiempo y la memoria.

## Compilación

Se necesita un compilador con C++17.

    make

Sin `make` (por ejemplo, en Windows con MinGW):

    g++ -std=c++17 -O2 src/*.cpp -o wiki

## Ejecución

Desde la carpeta raíz del proyecto, porque los datos se leen desde `data/`.

| Comando | Qué hace |
|---|---|
| `./wiki` | Consultas usando lista de adyacencia |
| `./wiki matriz` | Consultas usando matriz de adyacencia |
| `./wiki lista` | Consultas usando lista de adyacencia |
| `./wiki arcos` | Consultas usando lista de arcos |
| `./wiki ninguno` | No construye el grafo (referencia de memoria) |
| `./wiki medir Origen Destino` | Tablas 1 y 2; el par indicado es el 11 |

En la consulta se escriben los nombres como aparecen en `articulos.txt`
(se aceptan espacios en lugar de `_`). Para terminar, escribir `salir`.

## Estructura

    data/   articulos.txt y enlaces.txt
    src/    código fuente

## Funciones

### Articulos
| Función | Descripción |
|---|---|
| `cargar` | Lee los artículos y asigna un id a cada uno |
| `buscarId` | Devuelve el id de un nombre, o -1 si no existe |
| `nombre` | Devuelve el nombre de un id |
| `cantidad` | Número de artículos |

### Grafo y representaciones
`MatrizAdyacencia`, `ListaAdyacencia` y `ListaArcos` implementan las tres
primeras funciones.

| Función | Descripción |
|---|---|
| `agregarArco` | Agrega el enlace origen → destino |
| `siguienteVecino` | Entrega el siguiente vecino de un vértice, o -1 |
| `cantidadVertices` | Número de vértices |
| `cargar` | Lee `enlaces.txt` y agrega los arcos (común a las tres) |

### Buscador
| Función | Descripción |
|---|---|
| `bfs` | Búsqueda en anchura con una cola; devuelve el camino |
| `dfs` | Búsqueda en profundidad con una pila; devuelve el camino |
| `reconstruirCamino` | Arma el camino siguiendo los padres desde el destino |

### Consola
| Función | Descripción |
|---|---|
| `ejecutar` | Ciclo de consultas |
| `pedirArticulo` | Lee y valida un nombre de artículo |
| `mostrarCamino` | Imprime el camino y la cantidad de clics |

### Medicion
| Función | Descripción |
|---|---|
| `ejecutar` | Recorre los pares e imprime las tablas 1 y 2 |
| `cronometrar` | Promedia 10 repeticiones de una búsqueda |
| `clics` | Convierte un camino en el texto de la tabla 1 |

### main.cpp
| Función | Descripción |
|---|---|
| `main` | Lee el modo de ejecución y arranca el programa |
| `crearGrafo` | Crea la representación pedida |
| `medir` | Construye los tres grafos y lanza las mediciones |
