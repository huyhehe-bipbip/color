#include "BranchAndBoundSolver.h"

#include <algorithm>

BranchAndBoundSolver::BranchAndBoundSolver(const Graph& inputGraph)
    : graph(inputGraph),
      vertexCount(inputGraph.getVertexCount()),
      checkCount(0),
      colors(inputGraph.getVertexCount(), 0),
      bestColors(inputGraph.getVertexCount(), 0) {}

bool BranchAndBoundSolver::isSafe(int vertex, int color) {
    ++checkCount;

    for (int neighbor = 0; neighbor < vertexCount; ++neighbor) {
        if (graph.isAdjacent(vertex, neighbor) && colors[neighbor] == color) {
            return false;
        }
    }

    return true;
}

void BranchAndBoundSolver::branchAndBound(int vertex, int currentMaxColor, int& minColors) {
    if (vertex == vertexCount) {
        minColors = currentMaxColor;
        bestColors = colors;
        return;
    }

    for (int color = 1; color < minColors; ++color) {
        int nextMaxColor = std::max(currentMaxColor, color);

        if (nextMaxColor >= minColors) {
            continue;
        }

        if (isSafe(vertex, color)) {
            colors[vertex] = color;
            branchAndBound(vertex + 1, nextMaxColor, minColors);
            colors[vertex] = 0;
        }
    }
}

SolverResult BranchAndBoundSolver::solve() {
    SolverResult result;
    result.algorithmName = "Branch and Bound";
    checkCount = 0;
    std::fill(colors.begin(), colors.end(), 0);
    std::fill(bestColors.begin(), bestColors.end(), 0);

    int minColors = vertexCount + 1;
    branchAndBound(0, 0, minColors);

    result.colorCount = minColors;
    result.colors = bestColors;
    result.checkCount = checkCount;
    return result;
}
