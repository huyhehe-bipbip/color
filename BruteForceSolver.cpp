#include "BruteForceSolver.h"

BruteForceSolver::BruteForceSolver(const Graph& inputGraph)
    : graph(inputGraph),
      vertexCount(inputGraph.getVertexCount()),
      maxColors(0),
      checkCount(0),
      currentColors(inputGraph.getVertexCount(), 0),
      bestColors(inputGraph.getVertexCount(), 0) {}

bool BruteForceSolver::checkValid() {
    ++checkCount;

    for (int u = 0; u < vertexCount; ++u) {
        for (int v = u + 1; v < vertexCount; ++v) {
            if (graph.isAdjacent(u, v) && currentColors[u] == currentColors[v]) {
                return false;
            }
        }
    }

    return true;
}

bool BruteForceSolver::bruteForce(int vertex) {
    if (vertex == vertexCount) {
        if (checkValid()) {
            bestColors = currentColors;
            return true;
        }
        return false;
    }

    for (int color = 1; color <= maxColors; ++color) {
        currentColors[vertex] = color;

        if (bruteForce(vertex + 1)) {
            return true;
        }
    }

    currentColors[vertex] = 0;
    return false;
}

SolverResult BruteForceSolver::solve() {
    SolverResult result;
    result.algorithmName = "Brute Force";
    checkCount = 0;

    for (int k = 1; k <= vertexCount; ++k) {
        maxColors = k;
        std::fill(currentColors.begin(), currentColors.end(), 0);

        if (bruteForce(0)) {
            result.colorCount = k;
            result.colors = bestColors;
            result.checkCount = checkCount;
            return result;
        }
    }

    result.colorCount = vertexCount;
    result.colors = bestColors;
    result.checkCount = checkCount;
    return result;
}
