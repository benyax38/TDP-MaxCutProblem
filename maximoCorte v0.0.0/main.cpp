#include <iostream>
#include <limits>
#include "FileReader.h"
#include "Graph.h"
#include "BreakOutSearchSolver.h"
#include "HybridMaxCutSolver.h"
#include "OneFlipSolver.h"
#include "ScatterSearchSolver.h"

using namespace std;

int main() {
    int opcion;
    bool salir = false;

    FileReader reader;
    Graph graph; // Grafo principal del programa
    string folderPath = "instances";
    string fileName;

    while (!salir) {
        cout << "==============================\n";
        cout << "       PROBLEMA MAX CUT       \n";
        cout << "==============================\n";
        cout << "1. Cargar archivo de configuracion\n";
        cout << "2. Mejor solucion propuesta\n";
        cout << "3. Solucion aproximada (Escoja un algoritmo)\n";
        cout << "4. Calcular valor de un corte\n";
        cout << "5. Salir\n";
        cout << "------------------------------\n";
        cout << "Seleccione una opcion: ";

        cin >> opcion;

        // Validar entrada no numerica
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nEntrada no valida. Intente nuevamente.\n\n";
            continue;
        }

        cout << endl;

        switch (opcion) {

            case 1: {
                cout << "Ingrese el nombre del archivo (ej: grafo1.txt): ";
                cin >> fileName;

                if (reader.loadFromFolder(folderPath, fileName)) {
                    cout << "Archivo cargado correctamente.\n";

                    cout << "num vertices = " << reader.getNumVertices() << "\n";
                    cout << "num aristas = " << reader.getNumEdges() << "\n";

                    vector<Edge> graphEdges;
                    for (const auto& [u, v, w] : reader.getEdges()) {
                        graphEdges.push_back({u, v, w});
                    }

                    graph = Graph(reader.getNumVertices(), graphEdges);
                    cout << "Grafo creado correctamente.\n";

                } else {
                    cout << "No se pudo cargar el archivo.\n";
                }
                break;
            }

            case 2: {
                if (graph.getNumVertices() == 0) {
                    std::cout << "Error: primero debe cargar un archivo de grafo (opcion 1).\n";
                    break;
                }

                std::cout << "=== Solucion avanzada (Hybrid Max-Cut Solver) ===\n";

                HybridMaxCutSolver solver(graph);

                auto start = std::chrono::high_resolution_clock::now();

                std::vector<int> bestCut = solver.solve();

                auto end = std::chrono::high_resolution_clock::now();
                double execTime =
                    std::chrono::duration<double>(end - start).count();

                int bestValue = graph.computeCutValue(bestCut);

                std::cout << "\n=== Resultados Hybrid Max-Cut Solver ===\n";
                std::cout << "Valor del corte: " << bestValue << "\n";
                std::cout << "Tiempo de ejecucion (segundos): " << execTime << "\n";

                std::cout << "Vector solucion (0s y 1s):\n";
                for (int bit : bestCut) {
                    std::cout << bit << " ";
                }
                std::cout << "\n";

                break;
            }

            case 3: {

                if (graph.getNumVertices() == 0) {
                    cout << "Error: primero debe cargar un archivo de grafo (opcion 1).\n";
                    break;
                }

                int algoOption;

                cout << "=== Algoritmos de solucion ===\n";
                cout << "1) 1-flip\n";
                cout << "2) BreakOut Search\n";
                cout << "3) Scatter Search\n";
                cout << "Seleccione algoritmo: ";
                cin >> algoOption;

                switch (algoOption) {

                    // ===============================
                    // 1) 1-flip
                    // ===============================
                    case 1: {
                        cout << "\n=== 1-flip ===\n";

                        // Valor de iteraciones depende del numero de vertices
                        int n = graph.getNumVertices();
                        int maxIter = 100 * n;

                        if (maxIter <= 0) {
                            cout << "Error: el numero de iteraciones debe ser mayor que cero.\n";
                            break;
                        }

                        OneFlipSolver solver(graph, maxIter);
                        solver.solve();

                        cout << "\n=== Resultados 1-flip ===\n";
                        cout << "Valor del corte: " << solver.getBestValue() << "\n";
                        cout << "Tiempo de ejecucion (segundos): "
                            << solver.getExecutionTime() << "\n";

                        const vector<int>& bestCut = solver.getBestCut();
                        cout << "Vector solucion:\n";
                        for (int bit : bestCut) cout << bit << " ";
                        cout << "\n";

                        break;
                    }

                    // ===============================
                    // 2) BreakOut Search
                    // ===============================
                    case 2: {
                        cout << "\n=== BreakOut Search ===\n";

                        int n = graph.getNumVertices();
                        int maxIter = 500 * n;
                        int maxNoImprove = 10 * n;
                        int perturbationSize = max(1, min(5, n / 50));


                        if (maxIter <= 0 || maxNoImprove <= 0 || perturbationSize <= 0) {
                            cout << "Error: los parametros deben ser mayores que cero.\n";
                            break;
                        }

                        if (perturbationSize > graph.getNumVertices()) {
                            perturbationSize = graph.getNumVertices();
                            cout << "Aviso: el tamano de la perturbacion se ajusto a "
                                << perturbationSize << ".\n";
                        }

                        BreakOutSearchSolver solver(graph, maxIter, maxNoImprove, perturbationSize);
                        solver.solve();

                        cout << "\n=== Resultados BreakOut Search ===\n";
                        cout << "Valor del corte: " << solver.getBestValue() << "\n";
                        cout << "Tiempo de ejecucion (segundos): "
                            << solver.getExecutionTime() << "\n";

                        const vector<int>& bestCut = solver.getBestCut();
                        cout << "Vector solucion:\n";
                        for (int bit : bestCut) cout << bit << " ";
                        cout << "\n";

                        break;
                    }

                    // ===============================
                    // 3) Scatter Search
                    // ===============================
                    case 3: {
                        cout << "\n=== Scatter Search ===\n";

                        int n = graph.getNumVertices();

                        int refSetSize = min(20, max(10, n / 20));
                        int maxIter = 100 * n;


                        if (refSetSize <= 0 || maxIter <= 0) {
                            cout << "Error: los parametros deben ser mayores que cero.\n";
                            break;
                        }

                        if (refSetSize > graph.getNumVertices()) {
                            refSetSize = graph.getNumVertices();
                            cout << "Aviso: el tamano del RefSet se ajusto a "
                                << refSetSize << ".\n";
                        }

                        ScatterSearchSolver solver(graph, refSetSize, maxIter);
                        solver.solve();

                        cout << "\n=== Resultados Scatter Search ===\n";
                        cout << "Valor del corte: " << solver.getBestValue() << "\n";
                        cout << "Tiempo de ejecucion (segundos): "
                            << solver.getExecutionTime() << "\n";

                        const vector<int>& bestCut = solver.getBestCut();
                        cout << "Vector solucion:\n";
                        for (int bit : bestCut) cout << bit << " ";
                        cout << "\n";

                        break;
                    }

                    default:
                        cout << "Opcion de algoritmo invalida.\n";
                        break;
                }

                break;
            }
            
            case 4: {
                if (graph.getNumVertices() == 0) {
                    cout << "Primero debe cargar un archivo.\n";
                    break;
                }

                // Limpiar buffer antes del getline
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                while (true) {
                    string input;
                    cout << "Ingrese la secuencia de 0s y 1s (o 'q' para volver al menu): ";
                    getline(cin, input);

                    if (input == "q" || input == "Q") {
                        cout << "Volviendo al menu principal...\n";
                        break;
                    }

                    vector<int> cut;
                    bool valido = true;

                    for (char c : input) {
                        if (c == '0') {
                            cut.push_back(0);
                        }
                        else if (c == '1') {
                            cut.push_back(1);
                        }
                        else if (c == ' ') {
                            continue; // ignorar espacios
                        }
                        else {
                            valido = false;
                            break;
                        }
                    }

                    if (!valido) {
                        cout << "Error: la secuencia solo puede contener 0 y 1.\n";
                        continue;
                    }

                    if (cut.size() != static_cast<size_t>(graph.getNumVertices())) {
                        cout << "Error: la secuencia debe tener "
                            << graph.getNumVertices() << " valores.\n";
                        continue;
                    }

                    int resultado = graph.computeCutValue(cut);
                    cout << "Valor total del corte: " << resultado << "\n";
                }

                break;
            }

            case 5:
                cout << "→ Saliendo del programa...\n";
                salir = true;
                break;

            default:
                cout << "Opcion no valida. Intente nuevamente.\n";
                break;
        }

        cout << endl;
    }

    return 0;
}
