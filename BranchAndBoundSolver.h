#ifndef BRANCH_AND_BOUND_SOLVER_H
#define BRANCH_AND_BOUND_SOLVER_H

#include "Graph.h"
#include "SolverResult.h"

class BranchAndBoundSolver {
private:
    const Graph& graph;
    int vertexCount;
    long long checkCount;
    std::vector<int> colors;
    std::vector<int> bestColors;

    bool isSafe(int vertex, int color);
    void branchAndBound(int vertex, int currentMaxColor, int& minColors);

public:
    explicit BranchAndBoundSolver(const Graph& graph);
    SolverResult solve();
};

#endif
