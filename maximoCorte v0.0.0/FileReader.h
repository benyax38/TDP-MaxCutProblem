#ifndef FILEREADER_H
#define FILEREADER_H

#include <string>
#include <vector>
#include <tuple>

// Clase que representa un lector de archivos de grafos.
// Permite cargar archivos, verificar su existencia y almacenar
// información de vértices y aristas para su posterior uso en algoritmos.
class FileReader {
private:
    std::string filename;                       // Nombre del archivo a leer
    bool loaded;                                // Indica si el archivo fue cargado correctamente

    int numVertices;                            // Cantidad de vértices en el grafo
    int numEdges;                               // Cantidad de aristas en el grafo
    std::vector<std::tuple<int,int,int>> edges; // Lista de aristas (u, v, peso)

public:
    // Constructor por defecto
    FileReader();

    // Destructor
    ~FileReader();

    // Verifica si un archivo existe en la carpeta indicada
    bool fileExistsInFolder(const std::string& folderPath, const std::string& fileName);

    // Carga y lee un archivo dado su nombre
    bool loadFile(const std::string& fname);
    
    // Busca un archivo en una carpeta y lo carga si existe
    bool loadFromFolder(const std::string& folderPath, const std::string& fileName);

    // Resetea los datos internos del lector
    void clear();

    // Devuelve true si el archivo fue cargado correctamente
    bool isLoaded() const;

    // Retorna la cantidad de vértices del grafo
    int getNumVertices() const;

    // Retorna la cantidad de aristas del grafo
    int getNumEdges() const;

    // Retorna la lista de aristas del grafo
    const std::vector<std::tuple<int,int,int>>& getEdges() const;
};

#endif
