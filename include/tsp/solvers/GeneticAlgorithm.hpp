#pragma once

#include "tsp/solvers/ITSPSolver.hpp"
#include <string>
#include <utility>
#include <vector>

namespace tsp::solvers {

enum class CrossoverType {
    PMX,
    OX,
    CX
};

enum class MutationType {
    Insert,
    Invert,
    Swap
};

enum class SelectionType {
    Tournament,
    RankRoulette
};

struct GeneticAlgorithmConfig {
    CrossoverType crossover = CrossoverType::OX;
    MutationType mutation = MutationType::Insert;
    SelectionType selection = SelectionType::RankRoulette;

    /// Number of islands (beta in legacy). 1 = classical GA, >1 = Island Model
    std::size_t islands = 1;
    /// Individuals per island (gamma in legacy)
    std::size_t population_per_island = 50;
    /// Migration / ring crossover interval in generations (delta in legacy)
    std::size_t migration_interval = 10;
    /// Memetic local search steps per individual (pi in legacy, 0 = pure GA)
    std::size_t memetic_steps = 0;
    /// Mutation probability (sigma in legacy)
    double mutation_rate = 0.05;
    /// Number of generations (omega in legacy)
    std::size_t generations = 100;
    /// Tournament size for Tournament selection
    std::size_t tournament_size = 3;

    uint64_t seed = 42;
};

class GeneticAlgorithm : public ITSPSolver {
public:
    explicit GeneticAlgorithm(GeneticAlgorithmConfig config = {});

    [[nodiscard]] std::string name() const override;

    [[nodiscard]] SolverResult solve(
        const core::TSPInstance& instance,
        const core::Tour& initial_tour) override;

    [[nodiscard]] const GeneticAlgorithmConfig& config() const noexcept { return config_; }
    void set_config(const GeneticAlgorithmConfig& config) noexcept { config_ = config; }

    // Exposed genetic operators for unit testing
    [[nodiscard]] static std::pair<core::Tour, core::Tour> crossover_pmx(
        const core::Tour& parent1,
        const core::Tour& parent2,
        std::size_t pt1,
        std::size_t pt2);

    [[nodiscard]] static std::pair<core::Tour, core::Tour> crossover_ox(
        const core::Tour& parent1,
        const core::Tour& parent2,
        std::size_t pt1,
        std::size_t pt2);

    [[nodiscard]] static std::pair<core::Tour, core::Tour> crossover_cx(
        const core::Tour& parent1,
        const core::Tour& parent2);

    static void mutate_insert(core::Tour& tour, std::size_t from_idx, std::size_t to_idx);

private:
    GeneticAlgorithmConfig config_;
};

} // namespace tsp::solvers
