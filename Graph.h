#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include <vector>

class Graph {
private:
    int vertexCount;
    std::vector<std::vector<int> > adjacencyMatrix;

public:
    Graph();
    explicit Graph(int vertices);

    void loadFromFile(const std::string& filename);
    bool addEdge(int u, int v);
    bool isAdjacent(int u, int v) const;
    int getVertexCount() const;
    int degree(int vertex) const;
    void printAdjacencyMatrix() const;
};

#endif
