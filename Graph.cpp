#include "Graph.h"

#include <fstream>
#include <iostream>
#include <stdexcept>

Graph::Graph()
    : vertexCount(0) {}

Graph::Graph(int vertices)
    : vertexCount(vertices),
      adjacencyMatrix(vertices, std::vector<int>(vertices, 0)) {}

void Graph::loadFromFile(const std::string& filename) {
    std::ifstream inputFile(filename.c_str());

    if (!inputFile.is_open()) {
        throw std::runtime_error("Khong the mo file " + filename + ".");
    }

    int edgeCount = 0;
    if (!(inputFile >> vertexCount >> edgeCount)) {
        throw std::runtime_error("File input khong dung dinh dang: thieu V va E.");
    }

    if (vertexCount <= 0 || edgeCount < 0) {
        throw std::runtime_error("V phai > 0 va E phai >= 0.");
    }

    adjacencyMatrix.assign(vertexCount, std::vector<int>(vertexCount, 0));

    int loadedEdges = 0;
    for (int i = 0; i < edgeCount; ++i) {
        int u = 0;
        int v = 0;

        if (!(inputFile >> u >> v)) {
            throw std::runtime_error("File input khong dung dinh dang: thieu du lieu canh.");
        }

        if (u >= 0 && u < vertexCount && v >= 0 && v < vertexCount && isAdjacent(u, v)) {
            std::cout << "Canh (" << u << ", " << v
                      << ") bi trung lap, bo qua.\n";
            continue;
        }

        if (!addEdge(u, v)) {
            std::cout << "Canh (" << u << ", " << v
                      << ") khong hop le hoac la canh tu khuyen, bo qua.\n";
            continue;
        }

        ++loadedEdges;
    }

    std::cout << "Da nap do thi tu " << filename << ": "
              << vertexCount << " dinh, " << loadedEdges
              << "/" << edgeCount << " canh hop le.\n";
}

bool Graph::addEdge(int u, int v) {
    if (u < 0 || u >= vertexCount || v < 0 || v >= vertexCount || u == v) {
        return false;
    }

    adjacencyMatrix[u][v] = 1;
    adjacencyMatrix[v][u] = 1;
    return true;
}

bool Graph::isAdjacent(int u, int v) const {
    return adjacencyMatrix[u][v] == 1;
}

int Graph::getVertexCount() const {
    return vertexCount;
}

int Graph::degree(int vertex) const {
    int result = 0;

    for (int other = 0; other < vertexCount; ++other) {
        result += adjacencyMatrix[vertex][other];
    }

    return result;
}

void Graph::printAdjacencyMatrix() const {
    std::cout << "\nMa tran ke:\n";
    for (int i = 0; i < vertexCount; ++i) {
        for (int j = 0; j < vertexCount; ++j) {
            std::cout << adjacencyMatrix[i][j] << ' ';
        }
        std::cout << '\n';
    }
}
