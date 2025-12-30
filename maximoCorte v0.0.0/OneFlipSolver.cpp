#include "OneFlipSolver.h"
#include "Graph.h"
#include <random>
#include <limits>
#include <iostream>

using namespace std;

/*
    * Nombre: OneFlipSolver (Constructor)
    * Entradas: 
        - g: grafo sobre el cual se aplicará el algoritmo 1-flip
        - maxIter: número máximo de iteraciones
    * Salidas: Ninguna
    * Descripción: Inicializa el solver 1-flip con parámetros dados, sin solución inicial todavía.
*/
OneFlipSolver::OneFlipSolver(const Graph& g, int maxIter)
    : graph(g),
      maxIterations(maxIter),
      bestValue(0),
      executionTime(0.0),
      hasInitialSolution(false) {}

/*
    * Nombre: generateInitialSolution
    * Entradas: Ninguna
    * Salidas: Vector binario representando una solución inicial aleatoria
    * Descripción: Genera un corte inicial aleatorio del grafo donde cada vértice
      se asigna a uno de los dos conjuntos con igual probabilidad.
*/
vector<int> OneFlipSolver::generateInitialSolution() const {
    vector<int> cut(graph.getNumVertices());

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dist(0, 1);

    for (int i = 0; i < graph.getNumVertices(); ++i) {
        cut[i] = dist(gen);
    }

    return cut;
}

/*
    * Nombre: computeFlipDelta
    * Entradas: 
        - cut: vector binario de la solución actual
        - v: índice del vértice a evaluar
    * Salidas: Delta de cambio en el valor del corte si se flippea v
    * Descripción: Calcula el impacto en el valor del corte al invertir el conjunto
      de un vértice v. Solo recorre los vecinos de v y determina si las aristas
      empiezan o dejan de contribuir al corte.
*/
int OneFlipSolver::computeFlipDelta(const vector<int>& cut, int v) const {
    int delta = 0;

    // Recorremos solo los vecinos del vértice v
    for (const auto& [u, w] : graph.getAdj()[v]) {

        // Antes del flip: ¿la arista cruza el corte?
        bool before = (cut[v] != cut[u]);

        // Después del flip: v cambia de lado
        bool after = ((1 - cut[v]) != cut[u]);

        if (before && !after) {
            // La arista deja de contribuir
            delta -= w;
        } 
        else if (!before && after) {
            // La arista comienza a contribuir
            delta += w;
        }
    }

    return delta;
}

/*
    * Nombre: solve
    * Entradas: Ninguna
    * Salidas: Ninguna (actualiza bestCut, bestValue y executionTime)
    * Descripción: Ejecuta el algoritmo 1-flip completo. En cada iteración
      explora la vecindad de 1-flip, aplica la mejor mejora encontrada y actualiza
      la mejor solución global. Termina cuando no hay mejoras o se alcanza el máximo de iteraciones.
*/
void OneFlipSolver::solve() {
    auto start = chrono::high_resolution_clock::now();

    // Solución inicial
    vector<int> currentCut = hasInitialSolution
    ? initialCut
    : generateInitialSolution();
    int currentValue = graph.computeCutValue(currentCut);

    bestCut = currentCut;
    bestValue = currentValue;

    bool improvement = true;
    int iter = 0;

    while (improvement && iter < maxIterations) {
        improvement = false;

        int bestDelta = 0;
        int bestVertex = -1;

        // Explorar vecindad 1-flip
        for (int v = 0; v < graph.getNumVertices(); ++v) {
            int delta = computeFlipDelta(currentCut, v);

            if (delta > bestDelta) {
                bestDelta = delta;
                bestVertex = v;
            }
        }

        // Aplicar el mejor movimiento si hay mejora
        if (bestVertex != -1) {
            currentCut[bestVertex] = 1 - currentCut[bestVertex];
            currentValue += bestDelta;

            improvement = true;

            // Actualizar mejor solución global
            if (currentValue > bestValue) {
                bestValue = currentValue;
                bestCut = currentCut;
            }
        }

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
int OneFlipSolver::getBestValue() const {
    return bestValue;
}

/*
    * Nombre: getBestCut
    * Entradas: Ninguna
    * Salidas: Referencia constante al mejor corte encontrado
    * Descripción: Devuelve la solución binaria correspondiente al mejor corte.
*/
const vector<int>& OneFlipSolver::getBestCut() const {
    return bestCut;
}

/*
    * Nombre: getExecutionTime
    * Entradas: Ninguna
    * Salidas: Tiempo de ejecución del algoritmo en segundos
    * Descripción: Devuelve la duración total de la ejecución de solve().
*/
double OneFlipSolver::getExecutionTime() const {
    return executionTime;
}

/*
    * Nombre: setInitialSolution
    * Entradas: initialCut (vector binario representando un corte inicial)
    * Salidas: Ninguna
    * Descripción: Permite definir una solución inicial para iniciar el algoritmo
      desde un punto conocido. Marca que ya existe solución inicial.
*/
void OneFlipSolver::setInitialSolution(const vector<int>& initialCut) {
    this->initialCut = initialCut;
    hasInitialSolution = true;
}
