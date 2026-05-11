#include "BacktrackingSolver.h"
#include "BranchAndBoundSolver.h"
#include "BruteForceSolver.h"
#include "Graph.h"
#include "GreedySolver.h"
#include "SolverResult.h"

#include <chrono>
#include <exception>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

template <typename Solver>
SolverResult runAndMeasure(Solver& solver) {
    std::chrono::high_resolution_clock::time_point start =
        std::chrono::high_resolution_clock::now();

    SolverResult result = solver.solve();

    std::chrono::high_resolution_clock::time_point finish =
        std::chrono::high_resolution_clock::now();

    result.executionTimeMs =
        std::chrono::duration<double, std::milli>(finish - start).count();

    return result;
}

void printColors(const std::vector<int>& colors) {
    for (std::size_t i = 0; i < colors.size(); ++i) {
        std::cout << "V" << i << ":" << colors[i];
        if (i + 1 < colors.size()) {
            std::cout << ", ";
        }
    }
}

void printResultTable(const std::vector<SolverResult>& results) {
    std::cout << "\n==================== KET QUA SO SANH ====================\n";
    std::cout << std::left
              << std::setw(24) << "Thuat toan"
              << " | " << std::setw(8) << "So mau"
              << " | " << std::setw(15) << "Thoi gian (ms)"
              << " | " << std::setw(18) << "So lan check"
              << " | Cach to mau\n";
    std::cout << std::string(110, '-') << '\n';

    for (std::size_t i = 0; i < results.size(); ++i) {
        const SolverResult& result = results[i];
        std::cout << std::left
                  << std::setw(24) << result.algorithmName
                  << " | " << std::setw(8) << result.colorCount
                  << " | " << std::setw(15) << std::fixed << std::setprecision(4)
                  << result.executionTimeMs
                  << " | " << std::setw(18) << result.checkCount
                  << " | ";
        printColors(result.colors);
        std::cout << '\n';
    }
}

int main() {
    const std::string inputFileName = "input.txt";
    Graph graph;

    try {
        graph.loadFromFile(inputFileName);
    } catch (const std::exception& error) {
        std::cerr << "Loi: " << error.what() << '\n';
        std::cerr << "Vui long kiem tra lai file input.txt theo dinh dang:\n";
        std::cerr << "Dong 1: V E\n";
        std::cerr << "E dong tiep theo: u v\n";
        return 1;
    }

    graph.printAdjacencyMatrix();

    BruteForceSolver bruteForceSolver(graph);
    BacktrackingSolver backtrackingSolver(graph);
    GreedySolver greedySolver(graph);
    BranchAndBoundSolver branchAndBoundSolver(graph);

    std::vector<SolverResult> results;
    results.push_back(runAndMeasure(bruteForceSolver));
    results.push_back(runAndMeasure(backtrackingSolver));
    results.push_back(runAndMeasure(greedySolver));
    results.push_back(runAndMeasure(branchAndBoundSolver));

    printResultTable(results);

    return 0;
}
