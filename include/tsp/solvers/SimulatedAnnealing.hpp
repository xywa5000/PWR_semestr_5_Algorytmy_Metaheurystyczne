#pragma once

#include "tsp/solvers/ITSPSolver.hpp"
#include <optional>
#include <random>

namespace tsp::solvers {

struct SimulatedAnnealingConfig {
    /// Initial temperature factor: T0 = alpha * dimension (if initial_temperature not explicitly set)
    double alpha = 1.0;
    /// Cooling factor: T = beta * T
    double beta = 0.95;
    /// Epoch factor: epoch_length = max(1, size_t(gamma * T0)) or dimension-based
    double gamma = 0.5;
    /// Stop factor: max_non_improving = max(1, size_t(delta * dimension))
    double delta = 50.0;

    std::optional<double> initial_temperature = std::nullopt;
    double min_temperature = 1e-4;
    std::size_t max_iterations = 2000000;
    uint64_t seed = 42;
};

class SimulatedAnnealing : public ITSPSolver {
public:
    explicit SimulatedAnnealing(SimulatedAnnealingConfig config = {});

    [[nodiscard]] std::string name() const override;

    [[nodiscard]] SolverResult solve(
        const core::TSPInstance& instance,
        const core::Tour& initial_tour) override;

    [[nodiscard]] const SimulatedAnnealingConfig& config() const noexcept { return config_; }
    void set_config(const SimulatedAnnealingConfig& config) noexcept { config_ = config; }

private:
    SimulatedAnnealingConfig config_;
};

} // namespace tsp::solvers
