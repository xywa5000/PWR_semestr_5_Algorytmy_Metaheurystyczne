#pragma once

#include "tsp/solvers/ITSPSolver.hpp"
#include <optional>

namespace tsp::solvers {

enum class LocalSearchType {
    BestImprovement,
    FirstImprovement,
    RandomSample
};

struct LocalSearchConfig {
    LocalSearchType type = LocalSearchType::BestImprovement;
    std::size_t sample_size = 0; // Only for RandomSample
    std::size_t max_iterations = 100000;
};

class LocalSearch : public ITSPSolver {
public:
    explicit LocalSearch(LocalSearchConfig config = {});

    [[nodiscard]] std::string name() const override;

    [[nodiscard]] SolverResult solve(
        const core::TSPInstance& instance,
        const core::Tour& initial_tour) override;

private:
    LocalSearchConfig config_;
};

} // namespace tsp::solvers
