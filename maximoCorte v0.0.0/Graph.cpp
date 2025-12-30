#include "Graph.h"
#include <iostream>

/*
    * Nombre: Graph (Constructor por defecto)
    * Entradas: Ninguna
    * Salidas: Ninguna
    * Descripción: Inicializa un grafo vacío sin vértices ni aristas.
*/
Graph::Graph() : numVertices(0), numEdges(0) {}

/*
    * Nombre: Graph (Constructor con vértices y aristas)
    * Entradas: n (número de vértices), edges (lista de aristas)
    * Salidas: Ninguna
    * Descripción: Inicializa el grafo con n vértices y agrega las aristas
      en la lista de adyacencia. Valida que los índices de los vértices estén dentro del rango.
*/
Graph::Graph(int n, const std::vector<Edge>& edges) {
    numVertices = n;
    numEdges = edges.size();

    adj.assign(numVertices, {}); // Inicializar lista de adyacencia

    for (const Edge& e : edges) {
        if (e.u < 0 || e.u >= numVertices ||
            e.v < 0 || e.v >= numVertices) {
            std::cerr << "Error: arista con vértice fuera de rango\n";
            continue;
        }

        adj[e.u].push_back({e.v, e.weight});
        adj[e.v].push_back({e.u, e.weight}); // Grafo no dirigido
    }
}

/*
    * Nombre: clear
    * Entradas: Ninguna
    * Salidas: Ninguna
    * Descripción: Limpia el contenido del grafo, reiniciando el número de
      vértices, aristas y liberando la memoria de la lista de adyacencia.
*/
void Graph::clear() {
    numVertices = 0;
    numEdges = 0;
    adj.clear();
}

/*
    * Nombre: getNumVertices
    * Entradas: Ninguna
    * Salidas: Número de vértices del grafo
    * Descripción: Devuelve el número de vértices actualmente cargados en el grafo.
*/
int Graph::getNumVertices() const {
    return numVertices;
}

/*
    * Nombre: getNumEdges
    * Entradas: Ninguna
    * Salidas: Número de aristas del grafo
    * Descripción: Devuelve el número de aristas actualmente cargadas en el grafo.
*/
int Graph::getNumEdges() const {
    return numEdges;
}

/*
    * Nombre: getAdjList
    * Entradas: v (índice del vértice)
    * Salidas: Referencia constante a la lista de adyacencia del vértice v
    * Descripción: Devuelve las aristas adyacentes al vértice especificado.
*/
const std::vector<std::pair<int,int>>& Graph::getAdjList(int v) const {
    return adj[v];
}

/*
    * Nombre: getAdj
    * Entradas: Ninguna
    * Salidas: Referencia constante a la lista de adyacencia completa
    * Descripción: Devuelve toda la lista de adyacencia del grafo.
*/
const std::vector<std::vector<std::pair<int,int>>>& Graph::getAdj() const {
    return adj;
}

/*
    * Nombre: computeCutValue
    * Entradas: cut (vector binario representando un corte del grafo)
    * Salidas: Valor total del corte (suma de pesos de aristas cortadas)
    * Descripción: Calcula el valor de un corte del grafo. Una arista suma su
      peso si conecta vértices que pertenecen a conjuntos distintos del corte.
      Devuelve -1 si el tamaño del vector de corte no coincide con el número de vértices.
*/
int Graph::computeCutValue(const std::vector<int>& cut) const {
    if (cut.size() != static_cast<size_t>(numVertices)) {
        std::cerr << "Error: el tamaño del corte no coincide con el número de vértices.\n";
        return -1;
    }

    int total = 0;

    for (int u = 0; u < numVertices; ++u) {
        for (const auto& [v, w] : adj[u]) {
            if (cut[u] != cut[v]) {
                total += w; // Sumar peso si la arista conecta conjuntos distintos
            }
        }
    }

    // Cada arista se contó dos veces en el bucle
    return total / 2;
}
