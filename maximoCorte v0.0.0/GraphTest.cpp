#include <cassert>
#include <iostream>
#include <vector>
#include "Graph.h"

/* ============================================================
 * Helpers
 * ============================================================ */

void printHeader(const std::string& title) {
    std::cout << "\n============================================\n";
    std::cout << "[TEST] " << title << "\n";
    std::cout << "============================================\n";
}

void printOK() {
    std::cout << "  ✔ OK\n";
}

/* ============================================================
 * Tests
 * ============================================================ */

void testEmptyGraph() {
    printHeader("Constructor por defecto");

    Graph g;
    assert(g.getNumVertices() == 0);
    assert(g.getNumEdges() == 0);
    assert(g.getAdj().empty());

    printOK();
}

void testGraphConstruction() {
    printHeader("Constructor con vértices y aristas");

    std::vector<Edge> edges = {
        {0, 1, 5},
        {1, 2, 7}
    };

    Graph g(3, edges);

    assert(g.getNumVertices() == 3);
    assert(g.getNumEdges() == 2);

    const auto& adj0 = g.getAdjList(0);
    const auto& adj1 = g.getAdjList(1);
    const auto& adj2 = g.getAdjList(2);

    assert(adj0.size() == 1);
    assert(adj1.size() == 2);
    assert(adj2.size() == 1);

    printOK();
}

void testInvalidEdgesIgnored() {
    printHeader("Aristas con vértices fuera de rango");

    std::vector<Edge> edges = {
        {0, 1, 3},
        {0, 5, 10}  // inválida
    };

    Graph g(3, edges);

    assert(g.getNumVertices() == 3);
    assert(g.getNumEdges() == 2); // ojo: numEdges es el tamaño original

    assert(g.getAdjList(0).size() == 1);
    assert(g.getAdjList(1).size() == 1);
    assert(g.getAdjList(2).empty());

    printOK();
}

void testClearGraph() {
    printHeader("clear()");

    std::vector<Edge> edges = { {0, 1, 5} };
    Graph g(2, edges);

    g.clear();

    assert(g.getNumVertices() == 0);
    assert(g.getNumEdges() == 0);
    assert(g.getAdj().empty());

    printOK();
}

void testComputeCutValue() {
    printHeader("computeCutValue – casos válidos");

    std::vector<Edge> edges = {
        {0, 1, 5},
        {1, 2, 7},
        {0, 2, 3}
    };

    Graph g(3, edges);

    std::vector<int> cut1 = {0, 1, 0};
    int value1 = g.computeCutValue(cut1);

    std::cout << "  Corte {0,1,0} → valor esperado = 12\n";
    assert(value1 == 12);

    std::vector<int> cut2 = {0, 0, 0};
    int value2 = g.computeCutValue(cut2);

    std::cout << "  Corte {0,0,0} → valor esperado = 0\n";
    assert(value2 == 0);

    printOK();
}

void testComputeCutInvalid() {
    printHeader("computeCutValue – tamaño inválido");

    std::vector<Edge> edges = { {0, 1, 5} };
    Graph g(2, edges);

    std::vector<int> badCut = {0};

    int value = g.computeCutValue(badCut);
    assert(value == -1);

    printOK();
}

/* ============================================================
 * Main
 * ============================================================ */

int main() {
    std::cout << "\n========== TESTS Graph ==========\n";

    testEmptyGraph();
    testGraphConstruction();
    testInvalidEdgesIgnored();
    testClearGraph();
    testComputeCutValue();
    testComputeCutInvalid();

    std::cout << "\n TODOS LOS TESTS DE GRAPH PASARON CORRECTAMENTE \n";
    return 0;
}
