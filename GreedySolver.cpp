#include "GreedySolver.h"

#include <algorithm>
#include <numeric>

GreedySolver::GreedySolver(const Graph& inputGraph)
    : graph(inputGraph),
      vertexCount(inputGraph.getVertexCount()),
      checkCount(0),
      colors(inputGraph.getVertexCount(), 0) {}

bool GreedySolver::isSafe(int vertex, int color) {
    ++checkCount;

    for (int neighbor = 0; neighbor < vertexCount; ++neighbor) {
        if (graph.isAdjacent(vertex, neighbor) && colors[neighbor] == color) {
            return false;
        }
    }

    return true;
}

SolverResult GreedySolver::solve() {
    SolverResult result;
    result.algorithmName = "Greedy ";
    checkCount = 0;
    std::fill(colors.begin(), colors.end(), 0);

    std::vector<int> order(vertexCount);
    std::iota(order.begin(), order.end(), 0);

    std::sort(order.begin(), order.end(), [this](int left, int right) {
        if (graph.degree(left) == graph.degree(right)) {
            return left < right;
        }
        return graph.degree(left) > graph.degree(right);
    });

    for (std::size_t i = 0; i < order.size(); ++i) {
        int vertex = order[i];
        for (int color = 1; color <= vertexCount; ++color) {
            if (isSafe(vertex, color)) {
                colors[vertex] = color;
                break;
            }
        }
    }

    result.colorCount = *std::max_element(colors.begin(), colors.end());
    result.colors = colors;
    result.checkCount = checkCount;
    return result;
}
