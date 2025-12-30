#include "FileReader.h"
#include <fstream>
#include <iostream>
#include <filesystem>
namespace fs = std::filesystem;

/*
    * Nombre: FileReader (Constructor)
    * Entradas: Ninguna
    * Salidas: Ninguna
    * Descripción: Inicializa los atributos de control y conteo de vértices y aristas.
*/
FileReader::FileReader() {
    loaded = false;
    numVertices = 0;
    numEdges = 0;
}

/*
    * Nombre: ~FileReader (Destructor)
    * Entradas: Ninguna
    * Salidas: Ninguna
    * Descripción: Limpia cualquier dato cargado previamente llamando a clear().
*/
FileReader::~FileReader() {
    clear();
}

/*
    * Nombre: fileExistsInFolder
    * Entradas: folderPath (ruta de la carpeta), fileName (nombre del archivo)
    * Salidas: Booleano indicando si el archivo existe en la carpeta
    * Descripción: Recorre la carpeta y verifica si existe un archivo con el nombre dado.
*/
bool FileReader::fileExistsInFolder(const std::string& folderPath, const std::string& fileName) {
    try {
        // Recorre todos los elementos dentro del directorio
        for (const auto& entry : fs::directory_iterator(folderPath)) {
            // Comparar solo el nombre del archivo (sin la ruta completa)
            if (entry.path().filename() == fileName) {
                return true;
            }
        }
    } catch (const fs::filesystem_error& e) {
        std::cerr << "Error al acceder a la carpeta: " << e.what() << std::endl;
        return false;
    }

    return false; // No se encontró
}

/*
    * Nombre: loadFile
    * Entradas: fname (ruta completa del archivo a cargar)
    * Salidas: Booleano indicando si la carga fue exitosa
    * Descripción: Lee un archivo de grafo. La primera línea debe contener el número
      de vértices y aristas, seguido de las aristas con origen, destino y peso.
*/
bool FileReader::loadFile(const std::string& fname) {
    clear();                // Limpiar datos previos
    filename = fname;

    std::ifstream file(fname);
    if (!file.is_open()) {
        std::cerr << "Error: No se pudo abrir el archivo " << fname << std::endl;
        return false;
    }

    int n, m;
    file >> n >> m;

    if (file.fail() || n <= 0 || m < 0) {
        std::cerr << "Error: Formato invalido en la primera linea del archivo." << std::endl;
        return false;
    }

    numVertices = n;
    numEdges = m;

    int u, v, w;
    for (int i = 0; i < m; i++) {
        file >> u >> v >> w;

        if (file.fail()) {
            std::cerr << "Error: Formato invalido al leer las aristas (linea " 
                      << i + 2 << ")." << std::endl;
            return false;
        }

        u--; // Ajuste de índices para que comiencen en 0
        v--;

        // Validación simple de los índices de los vértices
        if (u < 0 || u >= n || v < 0 || v >= n) {
            std::cerr << "Error: Indice de vertice fuera de rango en arista "
                      << "(" << u << ", " << v << ")." << std::endl;
            return false;
        }

        edges.push_back({u, v, w}); // Guardar arista
    }

    loaded = true;
    return true;
}

/*
    * Nombre: loadFromFolder
    * Entradas: folderPath (ruta de la carpeta), fileName (nombre del archivo)
    * Salidas: Booleano indicando si la carga fue exitosa
    * Descripción: Verifica si el archivo existe en la carpeta y delega la lectura a loadFile.
*/
bool FileReader::loadFromFolder(const std::string& folderPath, const std::string& fileName) {
    if (!fileExistsInFolder(folderPath, fileName)) {
        std::cerr << "Error: El archivo '" << fileName 
                  << "' no existe en la carpeta '" << folderPath << "'." << std::endl;
        return false;
    }

    // Construir la ruta completa
    std::string fullPath = folderPath + "/" + fileName;

    // Delegar la lectura al método ya existente
    return loadFile(fullPath);
}

/*
    * Nombre: clear
    * Entradas: Ninguna
    * Salidas: Ninguna
    * Descripción: Limpia todos los datos cargados, reinicia atributos y libera memoria de las aristas.
*/
void FileReader::clear() {
    filename = "";
    loaded = false;
    numVertices = 0;
    numEdges = 0;
    edges.clear();
}

/*
    * Nombre: isLoaded
    * Entradas: Ninguna
    * Salidas: Booleano indicando si hay un archivo cargado
    * Descripción: Indica si un archivo ha sido cargado correctamente.
*/
bool FileReader::isLoaded() const {
    return loaded;
}

/*
    * Nombre: getNumVertices
    * Entradas: Ninguna
    * Salidas: Número de vértices del grafo cargado
    * Descripción: Devuelve el número de vértices.
*/
int FileReader::getNumVertices() const {
    return numVertices;
}

/*
    * Nombre: getNumEdges
    * Entradas: Ninguna
    * Salidas: Número de aristas del grafo cargado
    * Descripción: Devuelve el número de aristas.
*/
int FileReader::getNumEdges() const {
    return numEdges;
}

/*
    * Nombre: getEdges
    * Entradas: Ninguna
    * Salidas: Referencia constante al vector de tuplas (origen, destino, peso)
    * Descripción: Devuelve la lista de aristas cargadas.
*/
const std::vector<std::tuple<int,int,int>>& FileReader::getEdges() const {
    return edges;
}
