#include "HybridMaxCutSolver.h"
#include "BreakOutSearchSolver.h"
#include "ScatterSearchSolver.h"
#include <algorithm>
#include <chrono>
#include <iostream>

using namespace std;

/*
    * Nombre: HybridMaxCutSolver (Constructor)
    * Entradas: 
        - g: grafo sobre el cual se aplicará el algoritmo híbrido
    * Salidas: Ninguna
    * Descripción: Inicializa el solver híbrido con el grafo dado.
*/
HybridMaxCutSolver::HybridMaxCutSolver(const Graph& g)
    : graph(g) {}

/*
    * Nombre: solve
    * Entradas: Ninguna
    * Salidas: Vector binario representando el mejor corte encontrado
    * Descripción: Ejecuta el algoritmo híbrido Max-Cut combinando
      BreakOut Search (BOS) y Scatter Search. Flujo general:
      1) BOS para obtener solución inicial.
      2) Scatter Search para mejorar la solución.
      3) Intensificación final con BOS si queda tiempo.
      Se imprime información intermedia de cada etapa.
*/
vector<int> HybridMaxCutSolver::solve() {

    const int n = graph.getNumVertices();
    const int m = graph.getNumEdges();

    // =============================
    // Tiempo máximo automático
    // =============================
    double maxTimeSeconds = min(30.0, 0.002 * m + 0.01 * n);
    auto startTime = chrono::high_resolution_clock::now();

    // =============================
    // 1) Solución inicial con BOS
    // =============================
    BreakOutSearchSolver bos(
        graph,
        3000,   // maxIter
        400,    // maxNoImprove
        6       // perturbationSize
    );

    bos.solve();
    vector<int> bestSolution = bos.getBestCut();
    int bestCutValue = bos.getBestValue();

    cout << "[Hybrid] BOS inicial = " << bestCutValue << endl;

    // =============================
    // 2) Mejora con Scatter Search
    // =============================
    ScatterSearchSolver ss(
        graph,
        12,  // refSetSize
        6    // eliteSize
    );

    ss.solve();
    vector<int> ssSolution = ss.getBestCut();
    int ssCutValue = ss.getBestValue();

    cout << "[Hybrid] Scatter Search = " << ssCutValue << endl;

    // Actualizar mejor solución si Scatter Search mejora
    if (ssCutValue > bestCutValue) {
        bestSolution = ssSolution;
        bestCutValue = ssCutValue;
    }

    // =============================
    // 3) Intensificación final BOS
    // =============================
    auto now = chrono::high_resolution_clock::now();
    double elapsed =
        chrono::duration<double>(now - startTime).count();

    if (elapsed < maxTimeSeconds) {

        int remainingIter = static_cast<int>(
            (maxTimeSeconds - elapsed) * 100
        );

        BreakOutSearchSolver finalBos(
            graph,
            max(remainingIter, 500),
            300,
            4
        );

        finalBos.solve();
        vector<int> improved = finalBos.getBestCut();
        int improvedValue = finalBos.getBestValue();

        cout << "[Hybrid] BOS final = " << improvedValue << endl;

        if (improvedValue > bestCutValue) {
            bestSolution = improved;
            bestCutValue = improvedValue;
        }
    }

    cout << "[Hybrid] Mejor solucion final = " << bestCutValue << endl;

    return bestSolution;
}
