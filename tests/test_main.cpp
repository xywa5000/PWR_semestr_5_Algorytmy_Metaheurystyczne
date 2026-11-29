#include "tsp/core/TSPInstance.hpp"
#include "tsp/core/Tour.hpp"
#include "tsp/io/TSPLoader.hpp"
#include "tsp/io/CSVExporter.hpp"
#include "tsp/heuristics/MST.hpp"
#include "tsp/solvers/LocalSearch.hpp"
#include "tsp/solvers/SimulatedAnnealing.hpp"
#include "tsp/solvers/TabuSearch.hpp"
#include "tsp/solvers/GeneticAlgorithm.hpp"

#include <iostream>
#include <cassert>
#include <cmath>

void test_loader_and_mst() {
    std::cout << "[TEST] Running test_loader_and_mst..." << std::endl;
    auto instance = tsp::io::TSPLoader::load_from_file("datasets/10.tsp");
    assert(instance.dimension() == 10);
    assert(instance.coords().size() == 10);

    const auto& dist = instance.distance_matrix();
    assert(dist.dimension() == 10);

    auto mst_res = tsp::heuristics::MST::compute_prim(dist);
    assert(mst_res.total_weight > 0.0);

    auto tour_2approx = tsp::heuristics::MST::create_2approx_tour(dist);
    assert(tour_2approx.is_valid());
    assert(tour_2approx.size() == 10);

    const double approx_cost = tour_2approx.calculate_cost(dist);
    assert(approx_cost <= 2.0 * mst_res.total_weight);
    std::cout << "  [PASS] test_loader_and_mst passed!" << std::endl;
}

void test_delta_invert() {
    std::cout << "[TEST] Running test_delta_invert..." << std::endl;
    auto instance = tsp::io::TSPLoader::load_from_file("datasets/10.tsp");
    const auto& dist = instance.distance_matrix();

    auto tour = tsp::core::Tour::create_identity(10);
    const double initial_cost = tour.calculate_cost(dist);

    for (std::size_t i = 1; i < 8; ++i) {
        for (std::size_t j = i + 1; j < 9; ++j) {
            double predicted_delta = tsp::core::Tour::delta_invert(tour, dist, i, j);
            auto modified_tour = tour;
            modified_tour.apply_invert(i, j);
            double actual_cost = modified_tour.calculate_cost(dist);
            double actual_delta = actual_cost - initial_cost;

            assert(std::abs(predicted_delta - actual_delta) < 1e-6);
        }
    }
    std::cout << "  [PASS] test_delta_invert passed!" << std::endl;
}

void test_local_search() {
    std::cout << "[TEST] Running test_local_search..." << std::endl;
    auto instance = tsp::io::TSPLoader::load_from_file("datasets/10.tsp");
    const auto& dist = instance.distance_matrix();

    auto init_tour = tsp::heuristics::MST::create_2approx_tour(dist);
    double init_cost = init_tour.calculate_cost(dist);

    tsp::solvers::LocalSearch ls;
    auto result = ls.solve(instance, init_tour);

    assert(result.best_cost <= init_cost);
    assert(result.best_tour.is_valid());
    std::cout << "  [PASS] test_local_search passed!" << std::endl;
}

void test_simulated_annealing() {
    std::cout << "[TEST] Running test_simulated_annealing..." << std::endl;
    auto instance = tsp::io::TSPLoader::load_from_file("datasets/10.tsp");
    const auto& dist = instance.distance_matrix();

    auto init_tour = tsp::heuristics::MST::create_2approx_tour(dist);
    double init_cost = init_tour.calculate_cost(dist);

    tsp::solvers::SimulatedAnnealingConfig config;
    config.alpha = 2.0;
    config.beta = 0.95;
    config.gamma = 1.0;
    config.delta = 50.0;
    config.seed = 123;

    tsp::solvers::SimulatedAnnealing sa(config);
    auto result = sa.solve(instance, init_tour);

    assert(result.best_cost <= init_cost);
    assert(result.best_tour.is_valid());
    std::cout << "  [PASS] test_simulated_annealing passed!" << std::endl;
}

void test_tabu_search() {
    std::cout << "[TEST] Running test_tabu_search..." << std::endl;
    auto instance = tsp::io::TSPLoader::load_from_file("datasets/10.tsp");
    const auto& dist = instance.distance_matrix();

    auto init_tour = tsp::heuristics::MST::create_2approx_tour(dist);
    double init_cost = init_tour.calculate_cost(dist);

    tsp::solvers::TabuSearchConfig config;
    config.alpha = 0.5;
    config.beta = 10.0;
    config.use_aspiration = true;
    config.seed = 456;

    tsp::solvers::TabuSearch ts(config);
    auto result = ts.solve(instance, init_tour);

    assert(result.best_cost <= init_cost);
    assert(result.best_tour.is_valid());
    std::cout << "  [PASS] test_tabu_search passed!" << std::endl;
}

void test_genetic_operators() {
    std::cout << "[TEST] Running test_genetic_operators..." << std::endl;
    auto p1 = tsp::core::Tour({0, 1, 2, 3, 4, 5, 6, 7, 8, 9});
    auto p2 = tsp::core::Tour({9, 8, 7, 6, 5, 4, 3, 2, 1, 0});

    // Test PMX
    auto [pmx1, pmx2] = tsp::solvers::GeneticAlgorithm::crossover_pmx(p1, p2, 3, 6);
    assert(pmx1.is_valid());
    assert(pmx2.is_valid());

    // Test OX
    auto [ox1, ox2] = tsp::solvers::GeneticAlgorithm::crossover_ox(p1, p2, 2, 5);
    assert(ox1.is_valid());
    assert(ox2.is_valid());

    // Test CX
    auto [cx1, cx2] = tsp::solvers::GeneticAlgorithm::crossover_cx(p1, p2);
    assert(cx1.is_valid());
    assert(cx2.is_valid());

    // Test Insert Mutation
    auto mut_tour = p1;
    tsp::solvers::GeneticAlgorithm::mutate_insert(mut_tour, 1, 7);
    assert(mut_tour.is_valid());
    std::cout << "  [PASS] test_genetic_operators passed!" << std::endl;
}

void test_genetic_algorithm() {
    std::cout << "[TEST] Running test_genetic_algorithm..." << std::endl;
    auto instance = tsp::io::TSPLoader::load_from_file("datasets/10.tsp");
    const auto& dist = instance.distance_matrix();

    auto init_tour = tsp::heuristics::MST::create_2approx_tour(dist);
    double init_cost = init_tour.calculate_cost(dist);

    // Test Island Model GA with 3 islands and memetics
    tsp::solvers::GeneticAlgorithmConfig config;
    config.islands = 3;
    config.population_per_island = 20;
    config.migration_interval = 5;
    config.memetic_steps = 2;
    config.crossover = tsp::solvers::CrossoverType::OX;
    config.mutation = tsp::solvers::MutationType::Insert;
    config.generations = 30;
    config.seed = 789;

    tsp::solvers::GeneticAlgorithm ga(config);
    auto result = ga.solve(instance, init_tour);

    std::cout << "  Initial cost: " << init_cost << " -> Island GA cost: " << result.best_cost
              << " in " << result.iterations << " generations (" << result.duration.count() << "s)" << std::endl;

    assert(result.best_cost <= init_cost);
    assert(result.best_tour.is_valid());
    std::cout << "  [PASS] test_genetic_algorithm passed!" << std::endl;
}

int main() {
    try {
        test_loader_and_mst();
        test_delta_invert();
        test_local_search();
        test_simulated_annealing();
        test_tabu_search();
        test_genetic_operators();
        test_genetic_algorithm();
        std::cout << "\nALL TESTS PASSED SUCCESSFULLY!" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Test failed with exception: " << e.what() << std::endl;
        return 1;
    }
}
