#ifndef GREEDY_SOLVER_H
#define GREEDY_SOLVER_H

#include "Graph.h"
#include "SolverResult.h"

class GreedySolver {
private:
    const Graph& graph;
    int vertexCount;
    long long checkCount;
    std::vector<int> colors;

    bool isSafe(int vertex, int color);

public:
    explicit GreedySolver(const Graph& graph);
    SolverResult solve();
};

#endif
