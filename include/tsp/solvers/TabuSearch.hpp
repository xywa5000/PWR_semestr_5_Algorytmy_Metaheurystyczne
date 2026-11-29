#pragma once

#include "tsp/solvers/ITSPSolver.hpp"
#include <optional>
#include <cstdint>

namespace tsp::solvers {

struct TabuSearchConfig {
    /// Factor for tabu tenure: tenure = max(1, size_t(alpha * dimension))
    double alpha = 0.5;
    /// Factor for max non-improving iterations: stop = max(1, size_t(beta * dimension))
    double beta = 10.0;
    /// Explicit tabu tenure (overrides alpha if set)
    std::optional<std::size_t> explicit_tenure = std::nullopt;
    /// Explicit max non-improving steps (overrides beta if set)
    std::optional<std::size_t> explicit_max_non_improving = std::nullopt;
    /// 0 for exhaustive 2-opt neighborhood, or N > 0 for random subset of moves (as in legacy flag)
    std::size_t sample_size = 0;
    /// Whether to allow tabu moves if they strictly improve global best
    bool use_aspiration = true;
    /// Hard cap on total iterations
    std::size_t max_iterations = 100000;
    uint64_t seed = 42;
};

class TabuSearch : public ITSPSolver {
public:
    explicit TabuSearch(TabuSearchConfig config = {});

    [[nodiscard]] std::string name() const override;

    [[nodiscard]] SolverResult solve(
        const core::TSPInstance& instance,
        const core::Tour& initial_tour) override;

    [[nodiscard]] const TabuSearchConfig& config() const noexcept { return config_; }
    void set_config(const TabuSearchConfig& config) noexcept { config_ = config; }

private:
    TabuSearchConfig config_;
};

} // namespace tsp::solvers
