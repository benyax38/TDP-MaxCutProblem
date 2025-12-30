#include "BreakOutSearchSolver.h"
#include <random>
#include <algorithm>
#include <iostream>

/*
    * Nombre: BreakOutSearchSolver (Constructor)
    * Entradas: 
        - g: grafo sobre el cual se aplicará BOS
        - maxIter: número máximo de iteraciones
        - maxNoImprove: máximo de iteraciones sin mejora antes de diversificar
        - perturbationSize: tamaño máximo de perturbación
    * Salidas: Ninguna
    * Descripción: Inicializa el solver BOS con parámetros dados y valores por defecto.
*/
BreakOutSearchSolver::BreakOutSearchSolver(const Graph& g,
                                           int maxIter,
                                           int maxNoImprove,
                                           int perturbationSize)
    : graph(g),
      maxIter(maxIter),
      maxNoImprove(maxNoImprove),
      perturbationSize(perturbationSize),
      bestValue(-1),
      executionTime(0.0) {}

/*
    * Nombre: generateInitialSolution
    * Entradas: Ninguna
    * Salidas: Vector binario representando una solución inicial aleatoria
    * Descripción: Genera un corte inicial aleatorio del grafo donde cada vértice
      se asigna a uno de los dos conjuntos con igual probabilidad.
*/
std::vector<int> BreakOutSearchSolver::generateInitialSolution() const {
    int n = graph.getNumVertices();
    std::vector<int> cut(n);

    static std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<> dist(0, 1);

    for (int i = 0; i < n; ++i) {
        cut[i] = dist(gen);
    }

    return cut;
}

/*
    * Nombre: localSearch1Flip
    * Entradas: cut (vector binario representando la solución actual)
    * Salidas: Valor total del corte tras la búsqueda local
    * Descripción: Aplica búsqueda local 1-flip con delta caching.
      Selecciona el flip que mejora más el corte hasta que no haya mejora posible.
      Complejidad total: O(m), siendo m el número de aristas.
*/
int BreakOutSearchSolver::localSearch1Flip(std::vector<int>& cut) const {
    int n = graph.getNumVertices();
    int currentValue = graph.computeCutValue(cut);

    // Inicializar deltas para cada vértice
    std::vector<int> delta(n, 0);
    for (int v = 0; v < n; ++v) {
        delta[v] = computeFlipDelta(cut, v);
    }

    while (true) {
        int bestVertex = -1;
        int bestDelta = 0;

        // Selección del mejor flip
        for (int v = 0; v < n; ++v) {
            if (delta[v] > bestDelta) {
                bestDelta = delta[v];
                bestVertex = v;
            }
        }

        if (bestDelta <= 0)
            break;

        // Aplicar flip
        cut[bestVertex] ^= 1;
        currentValue += bestDelta;

        // Invertir delta del vértice flippeado
        delta[bestVertex] = -delta[bestVertex];

        // Actualizar solo vecinos del vértice flippeado
        for (const auto& [u, w] : graph.getAdj()[bestVertex]) {
            if (cut[u] == cut[bestVertex]) {
                delta[u] += 2 * w;
            } else {
                delta[u] -= 2 * w;
            }
        }
    }

    return currentValue;
}

/*
    * Nombre: perturb
    * Entradas: 
        - cut: vector binario de la solución actual
        - currentValue: valor actual del corte
    * Salidas: Ninguna (modifica cut y currentValue por referencia)
    * Descripción: Aplica perturbación aleatoria a un subconjunto de vértices
      para diversificación de la búsqueda.
*/
void BreakOutSearchSolver::perturb(std::vector<int>& cut, int& currentValue) const {
    int n = graph.getNumVertices();
    static std::mt19937 gen(std::random_device{}());

    std::vector<int> indices(n);
    for (int i = 0; i < n; ++i) indices[i] = i;

    std::shuffle(indices.begin(), indices.end(), gen);

    int p = std::max(1, std::min(perturbationSize, std::max(1, n / 50)));

    for (int i = 0; i < p; ++i) {
        int v = indices[i];
        int delta = computeFlipDelta(cut, v);
        cut[v] ^= 1;
        currentValue += delta;
    }
}

/*
    * Nombre: solve
    * Entradas: Ninguna
    * Salidas: Ninguna (actualiza bestCut, bestValue y executionTime)
    * Descripción: Ejecuta el algoritmo Break Out Search completo, alternando
      intensificación (local search) y diversificación (perturbación). Calcula
      también el tiempo de ejecución.
*/
void BreakOutSearchSolver::solve() {
    auto start = std::chrono::high_resolution_clock::now();

    // --- CHEQUEO PARA GRAFO VACÍO ---
    if (graph.getNumVertices() == 0) {
        bestCut.clear();
        bestValue = 0;
        executionTime = 0.0;
        return;
    }

    std::vector<int> currentCut = generateInitialSolution();
    int currentValue = graph.computeCutValue(currentCut);

    bestCut = currentCut;
    bestValue = currentValue;

    int noImprove = 0;
    int iter = 0;

    while (iter < maxIter && noImprove < maxNoImprove) {

        // Intensificación
        currentValue = localSearch1Flip(currentCut);

        if (currentValue > bestValue) {
            bestValue = currentValue;
            bestCut = currentCut;
            noImprove = 0;

            std::cout << "[BOS] Mejora | Iter " << iter
                      << " | Best = " << bestValue << "\n";
        } else {
            noImprove++;
        }

        // Diversificación
        perturb(currentCut, currentValue);

        iter++;
    }

    // Calcular tiempo de ejecución
    auto end = std::chrono::high_resolution_clock::now();
    executionTime = std::chrono::duration<double>(end - start).count();
}

/*
    * Nombre: computeFlipDelta
    * Entradas: 
        - cut: vector binario de la solución actual
        - v: índice del vértice a evaluar
    * Salidas: Delta de cambio en el valor del corte si se flippea v
    * Descripción: Calcula el impacto en el valor del corte al invertir el conjunto
      de un vértice v. Complejidad O(deg(v)).
*/
int BreakOutSearchSolver::computeFlipDelta(const std::vector<int>& cut, int v) const {
    int delta = 0;

    for (const auto& [u, w] : graph.getAdj()[v]) {
        if (cut[v] == cut[u]) {
            delta += w;
        } else {
            delta -= w;
        }
    }

    return delta;
}

/*
    * Nombre: getBestCut
    * Entradas: Ninguna
    * Salidas: Referencia constante al mejor corte encontrado
    * Descripción: Devuelve la solución binaria correspondiente al mejor corte.
*/
const std::vector<int>& BreakOutSearchSolver::getBestCut() const {
    return bestCut;
}

/*
    * Nombre: getBestValue
    * Entradas: Ninguna
    * Salidas: Mejor valor del corte encontrado
    * Descripción: Devuelve el valor máximo obtenido durante la ejecución.
*/
int BreakOutSearchSolver::getBestValue() const {
    return bestValue;
}

/*
    * Nombre: getExecutionTime
    * Entradas: Ninguna
    * Salidas: Tiempo de ejecución del algoritmo en segundos
    * Descripción: Devuelve la duración total de la ejecución de solve().
*/
double BreakOutSearchSolver::getExecutionTime() const {
    return executionTime;
}
