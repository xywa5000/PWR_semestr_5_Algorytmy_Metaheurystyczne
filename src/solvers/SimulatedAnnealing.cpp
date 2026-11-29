#include "tsp/solvers/SimulatedAnnealing.hpp"
#include <cmath>
#include <algorithm>

namespace tsp::solvers {

SimulatedAnnealing::SimulatedAnnealing(SimulatedAnnealingConfig config)
    : config_(config) {}

std::string SimulatedAnnealing::name() const {
    return "Simulated Annealing";
}

SolverResult SimulatedAnnealing::solve(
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

    double T = config_.initial_temperature.has_value()
                   ? config_.initial_temperature.value()
                   : (config_.alpha * static_cast<double>(n));
    if (T <= 0.0) T = 1.0;

    const std::size_t epoch_length = std::max<std::size_t>(1, static_cast<std::size_t>(config_.gamma * T));
    const std::size_t max_non_improving = std::max<std::size_t>(1, static_cast<std::size_t>(config_.delta * static_cast<double>(n)));

    std::mt19937_64 rng(config_.seed);
    std::uniform_int_distribution<std::size_t> dist_node(0, n - 1);
    std::uniform_real_distribution<double> dist_prob(0.0, 1.0);

    std::vector<double> history;
    history.reserve(1000);
    history.push_back(best_cost);

    std::size_t total_iterations = 0;
    std::size_t epoch_counter = 0;
    std::size_t non_improving_counter = 0;

    while (non_improving_counter < max_non_improving &&
           T > config_.min_temperature &&
           total_iterations < config_.max_iterations) {
        ++total_iterations;
        ++epoch_counter;

        std::size_t i = dist_node(rng);
        std::size_t j = dist_node(rng);
        if (i == j) continue;
        if (i > j) std::swap(i, j);

        const core::Distance delta = core::Tour::delta_invert(current_tour, dist, i, j);

        bool accept = false;
        if (delta < 0.0) {
            accept = true;
            non_improving_counter = 0;
        } else {
            const double p = std::exp(-delta / T);
            if (dist_prob(rng) < p) {
                accept = true;
            }
            ++non_improving_counter;
        }

        if (accept) {
            current_tour.apply_invert(i, j);
            current_cost += delta;

            if (current_cost < best_cost) {
                best_cost = current_cost;
                best_tour = current_tour;
            }
        }

        if (epoch_counter >= epoch_length) {
            epoch_counter = 0;
            T *= config_.beta;
        }

        if (total_iterations % 500 == 0) {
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
        .iterations = total_iterations,
        .history_cost = std::move(history)
    };
}

} // namespace tsp::solvers
