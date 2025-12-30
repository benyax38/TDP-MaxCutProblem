#ifndef BREAKOUT_SEARCH_SOLVER_H
#define BREAKOUT_SEARCH_SOLVER_H

#include <vector>
#include <chrono>
#include "Graph.h"

// Clase que implementa el algoritmo Breakout Search para encontrar
// un corte máximo en un grafo no dirigido y ponderado.
// Permite ejecutar el algoritmo con parámetros de iteración, tamaño de perturbación
// y número máximo de iteraciones sin mejora.
class BreakOutSearchSolver {
private:
    const Graph& graph;      // Referencia al grafo sobre el cual se aplica el algoritmo

    int maxIter;             // Número máximo de iteraciones
    int maxNoImprove;        // Número máximo de iteraciones sin mejora
    int perturbationSize;    // Tamaño de la perturbación aplicada al corte

    std::vector<int> bestCut; // Mejor corte encontrado
    int bestValue;            // Valor del mejor corte
    double executionTime;     // Tiempo de ejecución en segundos

    // Genera una solución inicial aleatoria
    std::vector<int> generateInitialSolution() const;

    // Aplica búsqueda local de un flip a la solución actual y retorna el valor
    int localSearch1Flip(std::vector<int>& cut) const;

    // Aplica una perturbación a la solución actual y actualiza su valor
    void perturb(std::vector<int>& cut, int& currentValue) const;

    // Calcula la variación de valor al hacer flip de un vértice en tiempo O(deg(v))
    int computeFlipDelta(const std::vector<int>& cut, int v) const;

public:
    // Constructor que inicializa el solver con el grafo y parámetros de control
    BreakOutSearchSolver(const Graph& g,
                         int maxIter,
                         int maxNoImprove,
                         int perturbationSize);

    // Ejecuta el algoritmo Breakout Search
    void solve();

    // Retorna el mejor corte encontrado
    const std::vector<int>& getBestCut() const;

    // Retorna el valor del mejor corte encontrado
    int getBestValue() const;

    // Retorna el tiempo de ejecución en segundos
    double getExecutionTime() const;
};

#endif
