#include "BacktrackingSolver.h"

BacktrackingSolver::BacktrackingSolver(const Graph& inputGraph)
    : graph(inputGraph),
      vertexCount(inputGraph.getVertexCount()),
      checkCount(0),
      colors(inputGraph.getVertexCount(), 0) {}

bool BacktrackingSolver::isSafe(int vertex, int color) {
    ++checkCount;

    for (int neighbor = 0; neighbor < vertexCount; ++neighbor) {
        if (graph.isAdjacent(vertex, neighbor) && colors[neighbor] == color) {
            return false;
        }
    }

    return true;
}

bool BacktrackingSolver::backtrack(int vertex, int k) {
    if (vertex == vertexCount) {
        return true;
    }

    for (int color = 1; color <= k; ++color) {
        if (isSafe(vertex, color)) {
            colors[vertex] = color;

            if (backtrack(vertex + 1, k)) {
                return true;
            }

            colors[vertex] = 0;
        }
    }

    return false;
}

SolverResult BacktrackingSolver::solve() {
    SolverResult result;
    result.algorithmName = "Backtracking";
    checkCount = 0;

    for (int k = 1; k <= vertexCount; ++k) {
        std::fill(colors.begin(), colors.end(), 0);

        if (backtrack(0, k)) {
            result.colorCount = k;
            result.colors = colors;
            result.checkCount = checkCount;
            return result;
        }
    }

    result.colorCount = vertexCount;
    result.colors = colors;
    result.checkCount = checkCount;
    return result;
}
