#ifndef SCATTER_SEARCH_SOLVER_H
#define SCATTER_SEARCH_SOLVER_H

#include <vector>
#include <chrono>
#include "Graph.h"

// Clase que implementa el algoritmo Scatter Search para el problema Max-Cut
// Mantiene un conjunto de soluciones de referencia (RefSet), combinando soluciones
// diversas y de buena calidad, y aplicando procesos de intensificación mediante búsqueda local
class ScatterSearchSolver {
private:
    // Estructura para almacenar una solución del RefSet junto a su valor
    struct RefSolution {
        std::vector<int> cut; // Solución (corte)
        int value;            // Valor del corte
    };

    const Graph& graph;       // Grafo de entrada
    int refSetSize;           // Tamaño del conjunto de referencia
    int maxIterations;        // Número máximo de iteraciones

    std::vector<RefSolution> refSet; // Conjunto de referencia (soluciones + valor)
    std::vector<int> bestCut;        // Mejor solución encontrada
    int bestValue;                    // Valor del mejor corte

    double executionTime;             // Tiempo total de ejecución en segundos

    // ===== Métodos auxiliares =====

    // Genera una solución inicial aleatoria
    std::vector<int> generateRandomSolution() const;

    // Inicializa el RefSet con soluciones diversas
    void initializeRefSet();

    // Combina dos soluciones del RefSet y retorna una nueva solución combinada
    std::vector<int> combineSolutions(const std::vector<int>& s1,
                                      const std::vector<int>& s2) const;

    // Aplica intensificación (búsqueda local) a una solución y retorna la mejorada
    std::vector<int> intensifySolution(const std::vector<int>& solution,
                                       int maxFlips) const;

public:
    // Constructor del solver Scatter Search con grafo, tamaño del RefSet y número máximo de iteraciones
    ScatterSearchSolver(const Graph& g, int refSize, int maxIter);

    // Ejecuta el algoritmo Scatter Search
    void solve();

    // Retorna el mejor valor de corte encontrado
    int getBestValue() const;

    // Retorna la mejor solución encontrada
    const std::vector<int>& getBestCut() const;

    // Retorna el tiempo de ejecución en segundos
    double getExecutionTime() const;
};

#endif // SCATTER_SEARCH_SOLVER_H
