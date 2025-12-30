#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <utility>

// Estructura que representa una arista ponderada no dirigida
struct Edge {
    int u;      // Vértice inicial de la arista
    int v;      // Vértice final de la arista
    int weight; // Peso de la arista
};

// Clase que representa un grafo no dirigido y ponderado utilizando lista de adyacencia
// Permite almacenar vértices y aristas, y calcular valores de cortes para algoritmos de grafos
class Graph {
private:
    int numVertices; // Cantidad de vértices del grafo
    int numEdges;    // Cantidad de aristas del grafo

    std::vector<std::vector<std::pair<int,int>>> adj; // adj[v] = lista de pares (vecino, peso)

public:
    // Constructor por defecto
    Graph();

    // Constructor que inicializa el grafo con n vértices y una lista de aristas
    Graph(int n, const std::vector<Edge>& edges);

    // Limpia todos los datos internos del grafo
    void clear();

    // Retorna la cantidad de vértices del grafo
    int getNumVertices() const;

    // Retorna la cantidad de aristas del grafo
    int getNumEdges() const;

    // Retorna la lista de adyacencia de un vértice específico
    const std::vector<std::pair<int,int>>& getAdjList(int v) const;

    // Retorna la lista de adyacencia completa del grafo
    const std::vector<std::vector<std::pair<int,int>>>& getAdj() const;

    // Calcula y retorna el valor del corte definido por el vector cut
    int computeCutValue(const std::vector<int>& cut) const;
};

#endif
