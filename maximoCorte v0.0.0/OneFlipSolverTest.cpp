#include <cassert>
#include <iostream>
#include "OneFlipSolver.h"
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
    std::cout << "[TEST] OneFlip solve() básico...\n";

    Graph g = buildSimpleGraph();
    OneFlipSolver solver(g, 100);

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

    // Valor válido
    int computed = g.computeCutValue(cut);
    assert(value == computed);
    assert(value >= 0);
    assert(value <= 6);

    // Tiempo válido
    assert(time >= 0.0);

    std::cout << "✔ solve() básico OK | Cut = " << value << "\n";
}

void testInitialSolutionRespected() {
    std::cout << "[TEST] solución inicial respetada...\n";

    Graph g = buildSimpleGraph();

    // Corte inicial conocido
    std::vector<int> initialCut = {0, 1, 0};
    int initialValue = g.computeCutValue(initialCut);

    OneFlipSolver solver(g, 1); // solo 1 iteración
    solver.setInitialSolution(initialCut);
    solver.solve();

    int finalValue = solver.getBestValue();

    // No debería empeorar
    assert(finalValue >= initialValue);

    std::cout << "✔ solución inicial respetada | Initial = "
              << initialValue << " Final = " << finalValue << "\n";
}

void testMultipleRuns() {
    std::cout << "[TEST] estabilidad en múltiples ejecuciones...\n";

    Graph g = buildSimpleGraph();

    for (int i = 0; i < 5; ++i) {
        OneFlipSolver solver(g, 50);
        solver.solve();

        assert(!solver.getBestCut().empty());
        assert(solver.getBestValue() >= 0);
    }

    std::cout << "✔ múltiples ejecuciones OK\n";
}

void testEmptyGraph() {
    std::cout << "[TEST] grafo vacío...\n";

    Graph g;
    OneFlipSolver solver(g, 10);
    solver.solve();

    assert(solver.getBestCut().empty());
    assert(solver.getBestValue() == 0);
    assert(solver.getExecutionTime() >= 0.0);

    std::cout << "✔ grafo vacío OK\n";
}

int main() {
    std::cout << "==== OneFlipSolver Tests ====\n";

    testSolveBasic();
    testInitialSolutionRespected();
    testMultipleRuns();
    testEmptyGraph();

    std::cout << "Todos los tests de OneFlipSolver pasaron correctamente\n";
    return 0;
}
