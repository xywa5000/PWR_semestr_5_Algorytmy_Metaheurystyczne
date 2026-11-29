#include "tsp/solvers/LocalSearch.hpp"
#include <chrono>
#include <random>

namespace tsp::solvers {

LocalSearch::LocalSearch(LocalSearchConfig config) : config_(config) {}

std::string LocalSearch::name() const {
    switch (config_.type) {
        case LocalSearchType::BestImprovement: return "LocalSearch (2-opt Best Improvement)";
        case LocalSearchType::FirstImprovement: return "LocalSearch (2-opt First Improvement)";
        case LocalSearchType::RandomSample: return "LocalSearch (2-opt Random Sample)";
    }
    return "LocalSearch";
}

SolverResult LocalSearch::solve(
    const core::TSPInstance& instance,
    const core::Tour& initial_tour) {
    const auto start_time = std::chrono::high_resolution_clock::now();

    const auto& dist = instance.distance_matrix();
    const std::size_t n = instance.dimension();

    core::Tour current_tour = initial_tour;
    core::Distance current_cost = current_tour.calculate_cost(dist);

    std::vector<double> history;
    history.push_back(current_cost);

    std::size_t iterations = 0;
    std::mt19937_64 rng(42);
    std::uniform_int_distribution<std::size_t> dist_node(0, n - 1);

    bool improved = true;
    while (improved && iterations < config_.max_iterations) {
        improved = false;
        ++iterations;

        if (config_.type == LocalSearchType::BestImprovement) {
            core::Distance best_delta = 0.0;
            std::size_t best_i = 0;
            std::size_t best_j = 0;

            for (std::size_t i = 0; i < n - 1; ++i) {
                for (std::size_t j = i + 1; j < n; ++j) {
                    const auto delta = core::Tour::delta_invert(current_tour, dist, i, j);
                    if (delta < best_delta) {
                        best_delta = delta;
                        best_i = i;
                        best_j = j;
                    }
                }
            }

            if (best_delta < -1e-9) {
                current_tour.apply_invert(best_i, best_j);
                current_cost += best_delta;
                improved = true;
            }
        } else if (config_.type == LocalSearchType::FirstImprovement) {
            for (std::size_t i = 0; i < n - 1 && !improved; ++i) {
                for (std::size_t j = i + 1; j < n && !improved; ++j) {
                    const auto delta = core::Tour::delta_invert(current_tour, dist, i, j);
                    if (delta < -1e-9) {
                        current_tour.apply_invert(i, j);
                        current_cost += delta;
                        improved = true;
                    }
                }
            }
        } else if (config_.type == LocalSearchType::RandomSample) {
            const std::size_t samples = config_.sample_size > 0 ? config_.sample_size : n;
            core::Distance best_delta = 0.0;
            std::size_t best_i = 0;
            std::size_t best_j = 0;

            for (std::size_t s = 0; s < samples; ++s) {
                std::size_t i = dist_node(rng);
                std::size_t j = dist_node(rng);
                if (i == j) continue;
                if (i > j) std::swap(i, j);

                const auto delta = core::Tour::delta_invert(current_tour, dist, i, j);
                if (delta < best_delta) {
                    best_delta = delta;
                    best_i = i;
                    best_j = j;
                }
            }

            if (best_delta < -1e-9) {
                current_tour.apply_invert(best_i, best_j);
                current_cost += best_delta;
                improved = true;
            }
        }

        history.push_back(current_cost);
    }

    const auto end_time = std::chrono::high_resolution_clock::now();

    return SolverResult{
        .best_tour = current_tour,
        .best_cost = current_cost,
        .duration = std::chrono::duration_cast<std::chrono::duration<double>>(end_time - start_time),
        .iterations = iterations,
        .history_cost = std::move(history)
    };
}

} // namespace tsp::solvers
