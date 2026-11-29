#include "tsp/solvers/TabuSearch.hpp"
#include <random>
#include <limits>
#include <algorithm>

namespace tsp::solvers {

TabuSearch::TabuSearch(TabuSearchConfig config) : config_(config) {}

std::string TabuSearch::name() const {
    return "Tabu Search";
}

SolverResult TabuSearch::solve(
    const core::TSPInstance& instance,
    const core::Tour& initial_tour) {
    const auto start_time = std::chrono::high_resolution_clock::now();

    const auto& dist = instance.distance_matrix();
    const std::size_t n = instance.dimension();

    if (n < 4) {
        return SolverResult{
            .best_tour = initial_tour,
            .best_cost = initial_tour.calculate_cost(dist),
            .duration = std::chrono::duration<double>(0.0),
            .iterations = 0,
            .history_cost = {initial_tour.calculate_cost(dist)}
        };
    }

    core::Tour current_tour = initial_tour;
    core::Distance current_cost = current_tour.calculate_cost(dist);

    core::Tour best_tour = current_tour;
    core::Distance best_cost = current_cost;

    const std::size_t tenure = config_.explicit_tenure.has_value()
                                   ? config_.explicit_tenure.value()
                                   : std::max<std::size_t>(1, static_cast<std::size_t>(config_.alpha * static_cast<double>(n)));

    const std::size_t max_non_improving = config_.explicit_max_non_improving.has_value()
                                              ? config_.explicit_max_non_improving.value()
                                              : std::max<std::size_t>(1, static_cast<std::size_t>(config_.beta * static_cast<double>(n)));

    // Tabu tenure table for vertex pairs (u, v)
    std::vector<std::size_t> tabu_matrix(n * n, 0);

    std::mt19937_64 rng(config_.seed);
    std::uniform_int_distribution<std::size_t> dist_node(0, n - 1);

    std::vector<double> history;
    history.reserve(1000);
    history.push_back(best_cost);

    std::size_t iteration = 0;
    std::size_t non_improving_counter = 0;

    while (non_improving_counter < max_non_improving && iteration < config_.max_iterations) {
        ++iteration;

        core::Distance best_candidate_delta = std::numeric_limits<core::Distance>::infinity();
        std::size_t best_i = 0;
        std::size_t best_j = 0;
        bool found_move = false;

        auto evaluate_pair = [&](std::size_t i, std::size_t j) {
            const auto u = current_tour[i];
            const auto v = current_tour[j];
            const bool is_tabu = tabu_matrix[u * n + v] >= iteration;

            const auto delta = core::Tour::delta_invert(current_tour, dist, i, j);
            const auto candidate_cost = current_cost + delta;

            if (is_tabu) {
                // Aspiration criterion
                if (config_.use_aspiration && candidate_cost < best_cost) {
                    if (delta < best_candidate_delta) {
                        best_candidate_delta = delta;
                        best_i = i;
                        best_j = j;
                        found_move = true;
                    }
                }
            } else {
                if (delta < best_candidate_delta) {
                    best_candidate_delta = delta;
                    best_i = i;
                    best_j = j;
                    found_move = true;
                }
            }
        };

        if (config_.sample_size > 0) {
            for (std::size_t s = 0; s < config_.sample_size; ++s) {
                std::size_t i = dist_node(rng);
                std::size_t j = dist_node(rng);
                if (i == j) continue;
                if (i > j) std::swap(i, j);
                evaluate_pair(i, j);
            }
        } else {
            for (std::size_t i = 0; i < n - 1; ++i) {
                for (std::size_t j = i + 1; j < n; ++j) {
                    evaluate_pair(i, j);
                }
            }
        }

        if (!found_move) {
            // No allowed move found
            break;
        }

        const auto u = current_tour[best_i];
        const auto v = current_tour[best_j];

        current_tour.apply_invert(best_i, best_j);
        current_cost += best_candidate_delta;

        // Set tabu tenure for these nodes
        tabu_matrix[u * n + v] = iteration + tenure;
        tabu_matrix[v * n + u] = iteration + tenure;

        if (current_cost < best_cost) {
            best_cost = current_cost;
            best_tour = current_tour;
            non_improving_counter = 0;
        } else {
            ++non_improving_counter;
        }

        if (iteration % 50 == 0) {
            history.push_back(best_cost);
        }
    }

    if (history.empty() || history.back() != best_cost) {
        history.push_back(best_cost);
    }

    const auto end_time = std::chrono::high_resolution_clock::now();

    return SolverResult{
        .best_tour = std::move(best_tour),
        .best_cost = best_cost,
        .duration = std::chrono::duration_cast<std::chrono::duration<double>>(end_time - start_time),
        .iterations = iteration,
        .history_cost = std::move(history)
    };
}

} // namespace tsp::solvers
