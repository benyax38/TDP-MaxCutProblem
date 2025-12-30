#ifndef HYBRID_MAX_CUT_SOLVER_H
#define HYBRID_MAX_CUT_SOLVER_H

#include <vector>
#include "Graph.h"

// Clase que implementa un orquestador híbrido para el problema Max-Cut
// Combina BreakOut Search y Scatter Search:
// 1) BOS para obtener una buena solución inicial
// 2) Scatter Search para diversificación
// 3) BOS final para intensificación
// El tiempo de ejecución se ajusta automáticamente según el tamaño del grafo
class HybridMaxCutSolver {
private:
    const Graph& graph; // Referencia al grafo sobre el cual se aplica el solver

public:
    // Constructor que inicializa el solver con el grafo de entrada
    explicit HybridMaxCutSolver(const Graph& graph);

    // Ejecuta el algoritmo híbrido y retorna el mejor corte encontrado
    std::vector<int> solve();
};

#endif // HYBRID_MAX_CUT_SOLVER_H
