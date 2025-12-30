#include "ScatterSearchSolver.h"
#include "OneFlipSolver.h"

#include <algorithm>
#include <random>
#include <limits>
#include <iostream>
#include <chrono>

using namespace std;

/*
    * Nombre: RefSolution (estructura interna)
    * Entradas: Ninguna
    * Salidas: Ninguna
    * Descripción: Representa una solución dentro del RefSet, contiene
      un corte (cut) y su valor asociado (value).
*/
struct RefSolution {
    vector<int> cut;
    int value;
};

/*
    * Nombre: ScatterSearchSolver (Constructor)
    * Entradas: 
        - g: grafo sobre el cual se aplicará Scatter Search
        - refSize: tamaño del RefSet
        - maxIter: número máximo de iteraciones
    * Salidas: Ninguna
    * Descripción: Inicializa el solver Scatter Search con parámetros dados
      y valores iniciales por defecto.
*/
ScatterSearchSolver::ScatterSearchSolver(const Graph& g, int refSize, int maxIter)
    : graph(g),
      refSetSize(refSize),
      maxIterations(maxIter),
      bestValue(0),
      executionTime(0.0) {}

/*
    * Nombre: generateRandomSolution
    * Entradas: Ninguna
    * Salidas: Vector binario representando una solución aleatoria
    * Descripción: Genera un corte inicial aleatorio donde cada vértice
      se asigna a uno de los dos conjuntos con igual probabilidad.
*/
vector<int> ScatterSearchSolver::generateRandomSolution() const {
    vector<int> cut(graph.getNumVertices());

    static thread_local mt19937 gen(random_device{}());
    uniform_int_distribution<> dist(0, 1);

    for (int i = 0; i < graph.getNumVertices(); ++i) {
        cut[i] = dist(gen);
    }

    return cut;
}

/*
    * Nombre: initializeRefSet
    * Entradas: Ninguna
    * Salidas: Ninguna (modifica refSet, bestCut y bestValue)
    * Descripción: Inicializa el RefSet generando soluciones aleatorias
      y mejorándolas mediante búsqueda local 1-flip. Mantiene las mejores
      soluciones ordenadas por valor.
*/
void ScatterSearchSolver::initializeRefSet() {
    refSet.clear();

    while ((int)refSet.size() < refSetSize) {
        vector<int> sol = generateRandomSolution();

        OneFlipSolver localSolver(graph, 30);
        localSolver.setInitialSolution(sol);
        localSolver.solve();

        vector<int> improved = localSolver.getBestCut();
        int value = graph.computeCutValue(improved);

        refSet.push_back({improved, value});

        if (value > bestValue || refSet.size() == 1) {
            bestValue = value;
            bestCut = improved;
        }
    }

    // Ordenar RefSet de mayor a menor valor
    sort(refSet.begin(), refSet.end(),
         [](const RefSolution& a, const RefSolution& b) {
             return a.value > b.value;
         });
}

/*
    * Nombre: combineSolutions
    * Entradas: s1, s2 (dos soluciones a combinar)
    * Salidas: Vector binario representando la solución combinada
    * Descripción: Combina dos soluciones. Para cada vértice que coincide
      en s1 y s2 se mantiene el mismo valor; de lo contrario se asigna aleatoriamente.
*/
vector<int> ScatterSearchSolver::combineSolutions(
    const vector<int>& s1,
    const vector<int>& s2) const {

    vector<int> combined(graph.getNumVertices());

    static thread_local mt19937 gen(random_device{}());
    uniform_int_distribution<> dist(0, 1);

    for (int i = 0; i < graph.getNumVertices(); ++i) {
        combined[i] = (s1[i] == s2[i]) ? s1[i] : dist(gen);
    }

    return combined;
}

/*
    * Nombre: intensifySolution
    * Entradas: 
        - solution: corte a intensificar
        - maxFlips: número máximo de iteraciones de 1-flip
    * Salidas: Vector binario representando la solución intensificada
    * Descripción: Aplica búsqueda local 1-flip a la solución dada para mejorarla.
*/
vector<int> ScatterSearchSolver::intensifySolution(
    const vector<int>& solution,
    int maxFlips) const {

    OneFlipSolver solver(graph, maxFlips);
    solver.setInitialSolution(solution);
    solver.solve();
    return solver.getBestCut();
}

/*
    * Nombre: solve
    * Entradas: Ninguna
    * Salidas: Ninguna (actualiza bestCut, bestValue y executionTime)
    * Descripción: Ejecuta el algoritmo completo de Scatter Search. Inicializa
      el RefSet, combina soluciones, aplica intensificación y actualiza
      continuamente la mejor solución encontrada. Termina cuando no hay mejoras
      o se alcanza el máximo de iteraciones.
*/
void ScatterSearchSolver::solve() {
    auto start = chrono::high_resolution_clock::now();

    initializeRefSet();

    int iter = 0;
    int noImprove = 0;
    const int maxNoImprove = 20;

    while (iter < maxIterations && noImprove < maxNoImprove) {

        const int maxCombine = min(8, (int)refSet.size());
        vector<RefSolution> candidates;

        // Combinar solo las mejores soluciones del RefSet
        for (int i = 0; i < maxCombine; ++i) {
            for (int j = i + 1; j < maxCombine; ++j) {

                vector<int> combined =
                    combineSolutions(refSet[i].cut, refSet[j].cut);

                int combinedValue = graph.computeCutValue(combined);

                // Filtro rápido: solo continuar si mejora la peor del RefSet
                if (combinedValue <= refSet.back().value)
                    continue;

                // Intensificación adaptativa
                int flips = (iter < 10) ? 60 : 30;
                vector<int> intensified = intensifySolution(combined, flips);

                int value = graph.computeCutValue(intensified);
                candidates.push_back({intensified, value});
            }
        }

        bool improvedThisIter = false;

        // Evaluar candidatos generados
        for (const RefSolution& cand : candidates) {

            if (cand.value > bestValue) {
                bestValue = cand.value;
                bestCut = cand.cut;
                improvedThisIter = true;

                cout << "[ScatterSearch] Nueva mejor solucion | "
                     << "Iter: " << iter
                     << " | Valor: " << bestValue << endl;
            }

            // Reemplazar la peor solución del RefSet si el candidato es mejor
            if (cand.value > refSet.back().value) {
                refSet.back() = cand;

                sort(refSet.begin(), refSet.end(),
                     [](const RefSolution& a, const RefSolution& b) {
                         return a.value > b.value;
                     });
            }
        }

        noImprove = improvedThisIter ? 0 : noImprove + 1;
        ++iter;
    }

    auto end = chrono::high_resolution_clock::now();
    executionTime = chrono::duration<double>(end - start).count();
}

/*
    * Nombre: getBestValue
    * Entradas: Ninguna
    * Salidas: Mejor valor del corte encontrado
    * Descripción: Devuelve el valor máximo obtenido durante la ejecución.
*/
int ScatterSearchSolver::getBestValue() const {
    return bestValue;
}

/*
    * Nombre: getBestCut
    * Entradas: Ninguna
    * Salidas: Referencia constante al mejor corte encontrado
    * Descripción: Devuelve la solución binaria correspondiente al mejor corte.
*/
const vector<int>& ScatterSearchSolver::getBestCut() const {
    return bestCut;
}

/*
    * Nombre: getExecutionTime
    * Entradas: Ninguna
    * Salidas: Tiempo de ejecución del algoritmo en segundos
    * Descripción: Devuelve la duración total de la ejecución de solve().
*/
double ScatterSearchSolver::getExecutionTime() const {
    return executionTime;
}
