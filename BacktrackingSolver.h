#ifndef BACKTRACKING_SOLVER_H
#define BACKTRACKING_SOLVER_H

#include "Graph.h"
#include "SolverResult.h"

class BacktrackingSolver {
private:
    const Graph& graph;
    int vertexCount;
    long long checkCount;
    std::vector<int> colors;

    bool isSafe(int vertex, int color);
    bool backtrack(int vertex, int k);

public:
    explicit BacktrackingSolver(const Graph& graph);
    SolverResult solve();
};

#endif
