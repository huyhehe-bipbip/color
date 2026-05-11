#ifndef SOLVER_RESULT_H
#define SOLVER_RESULT_H

#include <string>
#include <vector>

struct SolverResult {
    std::string algorithmName;
    int colorCount;
    std::vector<int> colors;
    long long checkCount;
    double executionTimeMs;

    SolverResult()
        : colorCount(0), checkCount(0), executionTimeMs(0.0) {}
};

#endif
