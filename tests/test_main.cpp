#include "tsp/core/TSPInstance.hpp"
#include "tsp/core/Tour.hpp"
#include "tsp/io/TSPLoader.hpp"
#include "tsp/io/CSVExporter.hpp"
#include "tsp/heuristics/MST.hpp"
#include "tsp/solvers/LocalSearch.hpp"
#include "tsp/solvers/SimulatedAnnealing.hpp"
#include "tsp/solvers/TabuSearch.hpp"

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
    std::cout << "  MST weight for 10.tsp: " << mst_res.total_weight << std::endl;

    auto tour_2approx = tsp::heuristics::MST::create_2approx_tour(dist);
    assert(tour_2approx.is_valid());
    assert(tour_2approx.size() == 10);

    const double approx_cost = tour_2approx.calculate_cost(dist);
    std::cout << "  2-approx tour cost: " << approx_cost << std::endl;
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

    std::cout << "  Initial cost: " << init_cost << " -> Optimized cost: " << result.best_cost
              << " in " << result.iterations << " iterations (" << result.duration.count() << "s)" << std::endl;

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

    std::cout << "  Initial cost: " << init_cost << " -> SA cost: " << result.best_cost
              << " in " << result.iterations << " iterations (" << result.duration.count() << "s)" << std::endl;

    assert(result.best_cost <= init_cost);
    assert(result.best_tour.is_valid());
    assert(!result.history_cost.empty());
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

    std::cout << "  Initial cost: " << init_cost << " -> TS cost: " << result.best_cost
              << " in " << result.iterations << " iterations (" << result.duration.count() << "s)" << std::endl;

    assert(result.best_cost <= init_cost);
    assert(result.best_tour.is_valid());
    assert(!result.history_cost.empty());
    std::cout << "  [PASS] test_tabu_search passed!" << std::endl;
}

int main() {
    try {
        test_loader_and_mst();
        test_delta_invert();
        test_local_search();
        test_simulated_annealing();
        test_tabu_search();
        std::cout << "\nALL TESTS PASSED SUCCESSFULLY!" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Test failed with exception: " << e.what() << std::endl;
        return 1;
    }
}
