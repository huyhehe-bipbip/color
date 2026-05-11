#ifndef BRUTE_FORCE_SOLVER_H
#define BRUTE_FORCE_SOLVER_H

#include "Graph.h"
#include "SolverResult.h"

class BruteForceSolver {
private:
    const Graph& graph;
    int vertexCount;
    int maxColors;
    long long checkCount;
    std::vector<int> currentColors;
    std::vector<int> bestColors;

    bool bruteForce(int vertex);
    bool checkValid();

public:
    explicit BruteForceSolver(const Graph& graph);
    SolverResult solve();
};

#endif
