#include <cassert>
#include <iostream>
#include "ScatterSearchSolver.h"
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
    std::cout << "[TEST] ScatterSearch solve() básico...\n";

    Graph g = buildSimpleGraph();
    ScatterSearchSolver solver(g, 6, 20);

    solver.solve();

    const auto& cut = solver.getBestCut();
    int value = solver.getBestValue();
    double time = solver.getExecutionTime();

    // Tamaño correcto
    assert(cut.size() == static_cast<size_t>(g.getNumVertices()));

    // Valores binarios
    for (int v : cut) {
        assert(v == 0 || v == 1);
    }

    // Valor consistente
    int computed = g.computeCutValue(cut);
    assert(value == computed);
    assert(value >= 0);
    assert(value <= 6);

    // Tiempo válido
    assert(time >= 0.0);

    std::cout << "✔ solve() básico OK | Cut = " << value << "\n";
}

void testMultipleRuns() {
    std::cout << "[TEST] estabilidad en múltiples ejecuciones...\n";

    Graph g = buildSimpleGraph();

    for (int i = 0; i < 3; ++i) {
        ScatterSearchSolver solver(g, 6, 15);
        solver.solve();

        assert(!solver.getBestCut().empty());
        assert(solver.getBestValue() >= 0);
    }

    std::cout << "✔ múltiples ejecuciones OK\n";
}

void testEmptyGraph() {
    std::cout << "[TEST] grafo vacío...\n";

    Graph g;
    ScatterSearchSolver solver(g, 4, 10);

    solver.solve();

    assert(solver.getBestCut().empty());
    assert(solver.getBestValue() == 0);
    assert(solver.getExecutionTime() >= 0.0);

    std::cout << "✔ grafo vacío OK\n";
}

int main() {
    std::cout << "==== ScatterSearchSolver Tests ====\n";

    testSolveBasic();
    testMultipleRuns();
    testEmptyGraph();

    std::cout << "Todos los tests de ScatterSearchSolver pasaron correctamente\n";
    return 0;
}
