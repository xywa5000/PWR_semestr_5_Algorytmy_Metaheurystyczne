#include "tsp/solvers/GeneticAlgorithm.hpp"
#include <algorithm>
#include <unordered_map>
#include <random>

namespace tsp::solvers {

GeneticAlgorithm::GeneticAlgorithm(GeneticAlgorithmConfig config)
    : config_(config) {
    if (config_.population_per_island < 2) config_.population_per_island = 2;
    if (config_.population_per_island % 2 != 0) ++config_.population_per_island;
    if (config_.islands < 1) config_.islands = 1;
}

std::string GeneticAlgorithm::name() const {
    std::string x_name = "OX";
    if (config_.crossover == CrossoverType::PMX) x_name = "PMX";
    else if (config_.crossover == CrossoverType::CX) x_name = "CX";

    if (config_.islands > 1) {
        return "Island Genetic Algorithm (" + x_name + ", " + std::to_string(config_.islands) + " islands)";
    }
    if (config_.memetic_steps > 0) {
        return "Memetic Algorithm (" + x_name + ")";
    }
    return "Genetic Algorithm (" + x_name + ")";
}

static core::Tour pmx_child(
    const core::Tour& p1,
    const core::Tour& p2,
    std::size_t pt1,
    std::size_t pt2) {
    const std::size_t n = p1.size();
    std::vector<core::NodeId> child(n, n);
    std::vector<bool> in_child(n, false);

    // Positions of alleles in p2
    std::vector<std::size_t> p2_pos(n);
    for (std::size_t i = 0; i < n; ++i) {
        p2_pos[p2[i]] = i;
    }

    // Step 1: copy segment from p1
    for (std::size_t i = pt1; i <= pt2; ++i) {
        child[i] = p1[i];
        in_child[p1[i]] = true;
    }

    // Step 2: map elements from p2 segment that are not yet in child
    for (std::size_t i = pt1; i <= pt2; ++i) {
        const auto val = p2[i];
        if (!in_child[val]) {
            std::size_t target_idx = i;
            while (target_idx >= pt1 && target_idx <= pt2) {
                target_idx = p2_pos[p1[target_idx]];
            }
            child[target_idx] = val;
            in_child[val] = true;
        }
    }

    // Step 3: fill rest from p2
    for (std::size_t i = 0; i < n; ++i) {
        if (child[i] == n) {
            child[i] = p2[i];
            in_child[p2[i]] = true;
        }
    }

    return core::Tour(std::move(child));
}

std::pair<core::Tour, core::Tour> GeneticAlgorithm::crossover_pmx(
    const core::Tour& parent1,
    const core::Tour& parent2,
    std::size_t pt1,
    std::size_t pt2) {
    if (pt1 > pt2) std::swap(pt1, pt2);
    auto c1 = pmx_child(parent1, parent2, pt1, pt2);
    auto c2 = pmx_child(parent2, parent1, pt1, pt2);
    return {std::move(c1), std::move(c2)};
}

std::pair<core::Tour, core::Tour> GeneticAlgorithm::crossover_ox(
    const core::Tour& parent1,
    const core::Tour& parent2,
    std::size_t pt1,
    std::size_t pt2) {
    const std::size_t n = parent1.size();
    if (pt1 > pt2) std::swap(pt1, pt2);

    std::vector<core::NodeId> c1(n, n);
    std::vector<core::NodeId> c2(n, n);
    std::vector<bool> in_c1(n, false);
    std::vector<bool> in_c2(n, false);

    for (std::size_t i = pt1; i <= pt2; ++i) {
        c1[i] = parent1[i];
        in_c1[parent1[i]] = true;
        c2[i] = parent2[i];
        in_c2[parent2[i]] = true;
    }

    auto fill_ox = [&](std::vector<core::NodeId>& child,
                       const core::Tour& other_parent,
                       std::vector<bool>& in_child) {
        std::size_t cur_child = (pt2 + 1) % n;
        std::size_t cur_other = (pt2 + 1) % n;
        std::size_t placed = (pt2 - pt1 + 1);

        while (placed < n) {
            const auto val = other_parent[cur_other];
            if (!in_child[val]) {
                child[cur_child] = val;
                in_child[val] = true;
                cur_child = (cur_child + 1) % n;
                ++placed;
            }
            cur_other = (cur_other + 1) % n;
        }
    };

    fill_ox(c1, parent2, in_c1);
    fill_ox(c2, parent1, in_c2);

    return {core::Tour(std::move(c1)), core::Tour(std::move(c2))};
}

std::pair<core::Tour, core::Tour> GeneticAlgorithm::crossover_cx(
    const core::Tour& parent1,
    const core::Tour& parent2) {
    const std::size_t n = parent1.size();
    std::vector<core::NodeId> c1(n, n);
    std::vector<core::NodeId> c2(n, n);
    std::vector<bool> visited(n, false);

    std::vector<std::size_t> p2_pos(n);
    for (std::size_t i = 0; i < n; ++i) {
        p2_pos[parent2[i]] = i;
    }

    // Cycle from index 0
    std::size_t idx = 0;
    while (!visited[idx]) {
        visited[idx] = true;
        c1[idx] = parent1[idx];
        c2[idx] = parent2[idx];
        idx = p2_pos[parent1[idx]];
    }

    for (std::size_t i = 0; i < n; ++i) {
        if (!visited[i]) {
            c1[i] = parent2[i];
            c2[i] = parent1[i];
        }
    }

    return {core::Tour(std::move(c1)), core::Tour(std::move(c2))};
}

void GeneticAlgorithm::mutate_insert(core::Tour& tour, std::size_t from_idx, std::size_t to_idx) {
    if (from_idx == to_idx || tour.size() < 2) return;
    auto val = tour[from_idx];
    if (from_idx < to_idx) {
        for (std::size_t i = from_idx; i < to_idx; ++i) {
            tour[i] = tour[i + 1];
        }
    } else {
        for (std::size_t i = from_idx; i > to_idx; --i) {
            tour[i] = tour[i - 1];
        }
    }
    tour[to_idx] = val;
}

struct Individual {
    core::Tour tour;
    core::Distance cost = 0.0;

    bool operator<(const Individual& other) const noexcept {
        return cost < other.cost; // Lower cost is better
    }
};

SolverResult GeneticAlgorithm::solve(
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

    std::mt19937_64 rng(config_.seed);
    std::uniform_real_distribution<double> dist_prob(0.0, 1.0);
    std::uniform_int_distribution<std::size_t> dist_node(0, n - 1);

    const std::size_t num_islands = config_.islands;
    const std::size_t pop_size = config_.population_per_island;

    // Initialize populations for each island
    std::vector<std::vector<Individual>> islands(num_islands, std::vector<Individual>(pop_size));

    Individual global_best{
        .tour = initial_tour,
        .cost = initial_tour.calculate_cost(dist)
    };

    for (std::size_t b = 0; b < num_islands; ++b) {
        for (std::size_t i = 0; i < pop_size; ++i) {
            core::Tour t;
            if (b == 0 && i == 0) {
                t = initial_tour;
            } else {
                t = core::Tour::create_random(n, rng);
            }
            const auto cost = t.calculate_cost(dist);
            islands[b][i] = Individual{std::move(t), cost};
            if (cost < global_best.cost) {
                global_best = islands[b][i];
            }
        }
        std::sort(islands[b].begin(), islands[b].end());
    }

    std::vector<double> history;
    history.reserve(config_.generations + 1);
    history.push_back(global_best.cost);

    // Cumulative probabilities for rank-based selection
    std::vector<double> rank_probs(pop_size);
    double total_rank_weight = 0.0;
    for (std::size_t i = 0; i < pop_size; ++i) {
        // Higher rank for lower cost (sorted ascending)
        const double weight = static_cast<double>(pop_size - i);
        total_rank_weight += weight;
        rank_probs[i] = total_rank_weight;
    }
    for (std::size_t i = 0; i < pop_size; ++i) {
        rank_probs[i] /= total_rank_weight;
    }

    auto select_parent = [&](const std::vector<Individual>& pop) -> const Individual& {
        if (config_.selection == SelectionType::Tournament) {
            std::size_t best_idx = dist_node(rng) % pop.size();
            for (std::size_t t = 1; t < config_.tournament_size; ++t) {
                std::size_t cand = dist_node(rng) % pop.size();
                if (pop[cand].cost < pop[best_idx].cost) {
                    best_idx = cand;
                }
            }
            return pop[best_idx];
        } else {
            // Rank Roulette
            const double r = dist_prob(rng);
            for (std::size_t i = 0; i < pop_size; ++i) {
                if (r <= rank_probs[i]) {
                    return pop[i];
                }
            }
            return pop.front();
        }
    };

    auto do_crossover = [&](const core::Tour& p1, const core::Tour& p2) {
        if (config_.crossover == CrossoverType::PMX) {
            std::size_t pt1 = dist_node(rng);
            std::size_t pt2 = dist_node(rng);
            return crossover_pmx(p1, p2, pt1, pt2);
        } else if (config_.crossover == CrossoverType::CX) {
            return crossover_cx(p1, p2);
        } else {
            std::size_t pt1 = dist_node(rng);
            std::size_t pt2 = dist_node(rng);
            return crossover_ox(p1, p2, pt1, pt2);
        }
    };

    for (std::size_t gen = 0; gen < config_.generations; ++gen) {
        const bool is_migration_step = (num_islands > 1) && ((gen + 1) % config_.migration_interval == 0);

        for (std::size_t b = 0; b < num_islands; ++b) {
            std::vector<Individual> next_generation;
            next_generation.reserve(pop_size);

            // Elitism: carry best individual forward
            next_generation.push_back(islands[b].front());

            while (next_generation.size() < pop_size) {
                const auto& p1 = select_parent(islands[b]);
                const auto& p2 = select_parent(islands[b]);

                auto [c1_tour, c2_tour] = do_crossover(p1.tour, p2.tour);

                // Mutation
                auto maybe_mutate = [&](core::Tour& t) {
                    if (dist_prob(rng) < config_.mutation_rate) {
                        std::size_t i = dist_node(rng);
                        std::size_t j = dist_node(rng);
                        if (config_.mutation == MutationType::Swap) {
                            t.apply_swap(i, j);
                        } else if (config_.mutation == MutationType::Invert) {
                            t.apply_invert(i, j);
                        } else {
                            mutate_insert(t, i, j);
                        }
                    }
                };

                maybe_mutate(c1_tour);
                maybe_mutate(c2_tour);

                // Memetic Local Search step
                if (config_.memetic_steps > 0) {
                    auto polish_tour = [&](core::Tour& t) {
                        for (std::size_t s = 0; s < config_.memetic_steps; ++s) {
                            std::size_t i = dist_node(rng);
                            std::size_t j = dist_node(rng);
                            if (i == j) continue;
                            if (i > j) std::swap(i, j);
                            if (core::Tour::delta_invert(t, dist, i, j) < -1e-6) {
                                t.apply_invert(i, j);
                            }
                        }
                    };
                    polish_tour(c1_tour);
                    polish_tour(c2_tour);
                }

                const double c1_cost = c1_tour.calculate_cost(dist);
                next_generation.push_back(Individual{std::move(c1_tour), c1_cost});

                if (next_generation.size() < pop_size) {
                    const double c2_cost = c2_tour.calculate_cost(dist);
                    next_generation.push_back(Individual{std::move(c2_tour), c2_cost});
                }
            }

            std::sort(next_generation.begin(), next_generation.end());
            islands[b] = std::move(next_generation);

            if (islands[b].front().cost < global_best.cost) {
                global_best = islands[b].front();
            }
        }

        // Ring migration between islands
        if (is_migration_step) {
            for (std::size_t b = 0; b < num_islands; ++b) {
                const std::size_t next_b = (b + 1) % num_islands;
                // Migrate top individual from island b to replace worst in island next_b
                islands[next_b].back() = islands[b].front();
                std::sort(islands[next_b].begin(), islands[next_b].end());
            }
        }

        history.push_back(global_best.cost);
    }

    const auto end_time = std::chrono::high_resolution_clock::now();

    return SolverResult{
        .best_tour = std::move(global_best.tour),
        .best_cost = global_best.cost,
        .duration = std::chrono::duration_cast<std::chrono::duration<double>>(end_time - start_time),
        .iterations = config_.generations,
        .history_cost = std::move(history)
    };
}

} // namespace tsp::solvers
