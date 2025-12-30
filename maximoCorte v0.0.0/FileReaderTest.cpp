#include <cassert>
#include <iostream>
#include <fstream>
#include <filesystem>
#include "FileReader.h"

namespace fs = std::filesystem;

/* ============================================================
 * Helpers
 * ============================================================ */

void printHeader(const std::string& title) {
    std::cout << "\n============================================\n";
    std::cout << "[TEST] " << title << "\n";
    std::cout << "============================================\n";
}

void createFile(const fs::path& path, const std::string& content) {
    std::ofstream file(path);
    file << content;
    file.close();
    std::cout << "  Archivo creado: " << path.filename() << std::endl;
}

/* ============================================================
 * Tests
 * ============================================================ */

void testFileExists() {
    printHeader("fileExistsInFolder");

    FileReader reader;
    fs::path dir = fs::temp_directory_path() / "filereader_manual";
    fs::create_directory(dir);

    createFile(dir / "graph.txt", "3 0");

    std::cout << "  Verificando archivo existente..." << std::endl;
    assert(reader.fileExistsInFolder(dir.string(), "graph.txt"));

    std::cout << "  Verificando archivo inexistente..." << std::endl;
    assert(!reader.fileExistsInFolder(dir.string(), "nope.txt"));

    fs::remove_all(dir);
    std::cout << "  ✔ OK\n";
}

void testLoadFileValid() {
    printHeader("loadFile - archivo válido");

    FileReader reader;
    fs::path file = fs::temp_directory_path() / "graph_valid.txt";

    createFile(file,
        "3 2\n"
        "1 2 5\n"
        "2 3 7\n"
    );

    assert(reader.loadFile(file.string()));
    assert(reader.isLoaded());
    assert(reader.getNumVertices() == 3);
    assert(reader.getNumEdges() == 2);
    assert(reader.getEdges().size() == 2);

    fs::remove(file);
    std::cout << "  ✔ OK\n";
}

void testLoadFileErrors() {
    printHeader("loadFile - errores");

    FileReader reader;

    std::cout << "  Archivo inexistente..." << std::endl;
    assert(!reader.loadFile("no_existe.txt"));

    fs::path badHeader = fs::temp_directory_path() / "bad_header.txt";
    createFile(badHeader, "0 -1");
    assert(!reader.loadFile(badHeader.string()));
    fs::remove(badHeader);

    fs::path badEdge = fs::temp_directory_path() / "bad_edge.txt";
    createFile(badEdge,
        "3 1\n"
        "1 2\n"
    );
    assert(!reader.loadFile(badEdge.string()));
    fs::remove(badEdge);

    fs::path outRange = fs::temp_directory_path() / "out_range.txt";
    createFile(outRange,
        "3 1\n"
        "1 5 10\n"
    );
    assert(!reader.loadFile(outRange.string()));
    fs::remove(outRange);

    std::cout << "  ✔ OK\n";
}

void testLoadFromFolder() {
    printHeader("loadFromFolder");

    FileReader reader;
    fs::path dir = fs::temp_directory_path() / "filereader_folder";
    fs::create_directory(dir);

    createFile(dir / "graph.txt", "2 0");

    assert(reader.loadFromFolder(dir.string(), "graph.txt"));
    assert(reader.isLoaded());

    std::cout << "  Archivo inexistente en carpeta..." << std::endl;
    assert(!reader.loadFromFolder(dir.string(), "nope.txt"));

    fs::remove_all(dir);
    std::cout << "  ✔ OK\n";
}

void testClear() {
    printHeader("clear");

    FileReader reader;
    fs::path file = fs::temp_directory_path() / "graph.txt";
    createFile(file, "2 0");

    reader.loadFile(file.string());
    reader.clear();

    assert(!reader.isLoaded());
    assert(reader.getNumVertices() == 0);
    assert(reader.getNumEdges() == 0);
    assert(reader.getEdges().empty());

    fs::remove(file);
    std::cout << "  ✔ OK\n";
}

/* ============================================================
 * Main
 * ============================================================ */

int main() {
    std::cout << "\n========== TESTS FileReader ==========\n";

    testFileExists();
    testLoadFileValid();
    testLoadFileErrors();
    testLoadFromFolder();
    testClear();

    std::cout << "\n TODOS LOS TESTS PASARON CORRECTAMENTE \n";
    return 0;
}

