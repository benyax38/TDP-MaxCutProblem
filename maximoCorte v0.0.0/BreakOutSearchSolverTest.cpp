#include <cassert>
#include <iostream>
#include "BreakOutSearchSolver.h"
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
 * Corte óptimo = 2 + 3 = 5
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
    std::cout << "[TEST] solve() básico...\n";

    Graph g = buildSimpleGraph();

    BreakOutSearchSolver solver(
        g,
        100,   // maxIter
        50,    // maxNoImprove
        3      // perturbationSize
    );

    solver.solve();

    const auto& bestCut = solver.getBestCut();
    int bestValue = solver.getBestValue();
    double time = solver.getExecutionTime();

    // Tamaño del corte
    assert(bestCut.size() == static_cast<size_t>(g.getNumVertices()));

    // Valor válido
    assert(bestValue >= 0);

    // El valor no puede superar la suma total de pesos (1+2+3=6)
    assert(bestValue <= 6);

    // Tiempo válido
    assert(time >= 0.0);

    std::cout << "✔ solve() básico OK\n";
}

void testSolveMultipleRuns() {
    std::cout << "[TEST] estabilidad en múltiples ejecuciones...\n";

    Graph g = buildSimpleGraph();

    for (int i = 0; i < 5; ++i) {
        BreakOutSearchSolver solver(g, 50, 30, 2);
        solver.solve();

        assert(!solver.getBestCut().empty());
        assert(solver.getBestValue() >= 0);
    }

    std::cout << "✔ múltiples ejecuciones OK\n";
}

void testEmptyGraph() {
    std::cout << "[TEST] grafo vacío...\n";

    Graph g; // grafo vacío

    BreakOutSearchSolver solver(g, 10, 5, 1);
    solver.solve();

    assert(solver.getBestCut().empty());
    assert(solver.getBestValue() == 0 || solver.getBestValue() == -1);
    assert(solver.getExecutionTime() >= 0.0);

    std::cout << "✔ grafo vacío OK\n";
}

int main() {
    std::cout << "==== BreakOutSearchSolver Tests ====\n";

    testSolveBasic();
    testSolveMultipleRuns();
    testEmptyGraph();

    std::cout << "Todos los tests de BreakOutSearchSolver pasaron correctamente\n";
    return 0;
}
