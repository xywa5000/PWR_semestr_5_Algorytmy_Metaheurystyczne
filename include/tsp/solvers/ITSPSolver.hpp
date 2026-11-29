#pragma once

#include "tsp/core/TSPInstance.hpp"
#include "tsp/core/Tour.hpp"
#include <chrono>
#include <vector>
#include <string>

namespace tsp::solvers {

struct SolverResult {
    core::Tour best_tour;
    core::Distance best_cost = 0.0;
    std::chrono::duration<double> duration{0.0};
    std::size_t iterations = 0;
    std::vector<double> history_cost; // Convergence trace
};

class ITSPSolver {
public:
    virtual ~ITSPSolver() = default;

    [[nodiscard]] virtual std::string name() const = 0;
    [[nodiscard]] virtual SolverResult solve(
        const core::TSPInstance& instance,
        const core::Tour& initial_tour) = 0;
};

} // namespace tsp::solvers
