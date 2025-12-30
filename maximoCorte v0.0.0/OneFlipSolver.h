#ifndef ONE_FLIP_SOLVER_H
#define ONE_FLIP_SOLVER_H

#include <vector>
#include <chrono>
#include "Graph.h"

// Clase que implementa el algoritmo de búsqueda local 1-flip para el problema Max-Cut
// Parte de una solución inicial y en cada iteración evalúa el efecto de cambiar (flip) un solo vértice
// Se acepta el mejor movimiento que mejore el valor del corte hasta alcanzar un óptimo local o el máximo de iteraciones
class OneFlipSolver {
private:
    const Graph& graph;      // Grafo de entrada
    int maxIterations;       // Número máximo de iteraciones permitidas

    std::vector<int> bestCut; // Mejor solución encontrada (0s y 1s)
    int bestValue;            // Valor del mejor corte

    double executionTime;     // Tiempo total de ejecución en segundos

    std::vector<int> initialCut; // Solución inicial opcional
    bool hasInitialSolution;      // Indica si se proporcionó una solución inicial

    // ===== Métodos auxiliares =====

    // Genera una solución inicial aleatoria
    std::vector<int> generateInitialSolution() const;

    // Calcula la variación en el valor del corte al aplicar un flip sobre el vértice v
    int computeFlipDelta(const std::vector<int>& cut, int v) const;

public:
    // Constructor del solver 1-flip con grafo y número máximo de iteraciones
    OneFlipSolver(const Graph& g, int maxIter);

    // Ejecuta el algoritmo 1-flip
    void solve();

    // Retorna el mejor valor de corte encontrado
    int getBestValue() const;

    // Retorna la mejor solución encontrada
    const std::vector<int>& getBestCut() const;

    // Retorna el tiempo de ejecución en segundos
    double getExecutionTime() const;

    // Permite establecer una solución inicial personalizada
    void setInitialSolution(const std::vector<int>& initialCut);
};

#endif // ONE_FLIP_SOLVER_H
