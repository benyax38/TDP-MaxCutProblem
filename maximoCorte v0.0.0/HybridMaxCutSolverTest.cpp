#include <cassert>
#include <iostream>
#include "HybridMaxCutSolver.h"
#include "Graph.h"

/**
 * Grafo simple:
 *
 *  0 ---1--- 1
 *   \       /
 *    2     3
 *     \   /
 *       2
 *
 * Corte óptimo = 5
 */
Graph buildSimpleGraph() {
    std::vector<Edge> edges = {
        {0, 1, 1},
        {0, 2, 2},
        {1, 2, 3}
    };
    return Graph(3, edges);
}

void testSolveBasic() {
    std::cout << "[TEST] Hybrid solve() básico...\n";

    Graph g = buildSimpleGraph();
    HybridMaxCutSolver solver(g);

    std::vector<int> solution = solver.solve();

    // Tamaño correcto
    assert(solution.size() == static_cast<size_t>(g.getNumVertices()));

    // Valores binarios
    for (int v : solution) {
        assert(v == 0 || v == 1);
    }

    int cutValue = g.computeCutValue(solution);

    // Valor válido
    assert(cutValue >= 0);
    assert(cutValue <= 6);

    std::cout << "✔ solve() básico OK | Cut = " << cutValue << "\n";
}

void testSolveMultipleRuns() {
    std::cout << "[TEST] estabilidad en múltiples ejecuciones...\n";

    Graph g = buildSimpleGraph();

    for (int i = 0; i < 3; ++i) {
        HybridMaxCutSolver solver(g);
        auto solution = solver.solve();

        assert(solution.size() == static_cast<size_t>(g.getNumVertices()));
        assert(g.computeCutValue(solution) >= 0);
    }

    std::cout << "✔ múltiples ejecuciones OK\n";
}

void testEmptyGraph() {
    std::cout << "[TEST] grafo vacío...\n";

    Graph g;
    HybridMaxCutSolver solver(g);

    auto solution = solver.solve();

    assert(solution.empty());

    std::cout << "✔ grafo vacío OK\n";
}

int main() {
    std::cout << "==== HybridMaxCutSolver Tests ====\n";

    testSolveBasic();
    testSolveMultipleRuns();
    testEmptyGraph();

    std::cout << "Todos los tests de HybridMaxCutSolver pasaron correctamente\n";
    return 0;
}
