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
#include <string>
#include <memory>
#include <filesystem>

void print_usage(const char* prog_name) {
    std::cout << "Usage: " << prog_name << " <path_to_tsp_file> [options]\n\n"
              << "General Options:\n"
              << "  --solver <ls_best|ls_first|sa|ts|ga|mst> Select algorithm (default: ls_best)\n"
              << "  --init <mst|random>                     Initial solution method (default: mst)\n"
              << "  --seed <N>                              Random seed (default: 42)\n"
              << "  --export <prefix>                       Export solution and convergence CSV files\n"
              << "  --help                                  Display this help message\n\n"
              << "SA / TS Hyperparameters:\n"
              << "  --alpha <val>                           SA temp multiplier / TS tenure factor\n"
              << "  --beta <val>                            SA cooling rate / TS stop factor\n"
              << "  --gamma <val>                           SA epoch factor\n"
              << "  --delta <val>                           SA stop factor\n"
              << "  --sample <N>                            Neighborhood sample size for TS (0 = full, default: 0)\n\n"
              << "Genetic Algorithm Options:\n"
              << "  --crossover <ox|pmx|cx>                 Crossover type (default: ox)\n"
              << "  --mutation-type <insert|invert|swap>    Mutation operator (default: insert)\n"
              << "  --islands <N>                           Number of islands beta (default: 1)\n"
              << "  --pop <N>                               Population size per island gamma (default: 50)\n"
              << "  --migration <N>                         Migration interval delta (default: 10)\n"
              << "  --memetic <N>                           Memetic local search steps pi (default: 0)\n"
              << "  --mutation-rate <val>                   Mutation rate sigma (default: 0.05)\n"
              << "  --generations <N>                       Number of generations omega (default: 100)\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        print_usage(argv[0]);
        return 1;
    }

    std::string tsp_path_str;
    std::string solver_choice = "ls_best";
    std::string init_choice = "mst";
    std::string export_prefix;

    double alpha = -1.0;
    double beta = -1.0;
    double gamma = -1.0;
    double delta = -1.0;
    std::size_t sample_size = 0;
    uint64_t seed = 42;

    // GA specific
    std::string crossover_str = "ox";
    std::string mutation_str = "insert";
    std::size_t islands = 1;
    std::size_t pop_size = 50;
    std::size_t migration_interval = 10;
    std::size_t memetic_steps = 0;
    double mutation_rate = 0.05;
    std::size_t generations = 100;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--help" || arg == "-h") {
            print_usage(argv[0]);
            return 0;
        } else if (arg == "--solver" && i + 1 < argc) {
            solver_choice = argv[++i];
        } else if (arg == "--init" && i + 1 < argc) {
            init_choice = argv[++i];
        } else if (arg == "--alpha" && i + 1 < argc) {
            alpha = std::stod(argv[++i]);
        } else if (arg == "--beta" && i + 1 < argc) {
            beta = std::stod(argv[++i]);
        } else if (arg == "--gamma" && i + 1 < argc) {
            gamma = std::stod(argv[++i]);
        } else if (arg == "--delta" && i + 1 < argc) {
            delta = std::stod(argv[++i]);
        } else if (arg == "--sample" && i + 1 < argc) {
            sample_size = std::stoull(argv[++i]);
        } else if (arg == "--seed" && i + 1 < argc) {
            seed = std::stoull(argv[++i]);
        } else if (arg == "--export" && i + 1 < argc) {
            export_prefix = argv[++i];
        } else if (arg == "--crossover" && i + 1 < argc) {
            crossover_str = argv[++i];
        } else if (arg == "--mutation-type" && i + 1 < argc) {
            mutation_str = argv[++i];
        } else if (arg == "--islands" && i + 1 < argc) {
            islands = std::stoull(argv[++i]);
        } else if (arg == "--pop" && i + 1 < argc) {
            pop_size = std::stoull(argv[++i]);
        } else if (arg == "--migration" && i + 1 < argc) {
            migration_interval = std::stoull(argv[++i]);
        } else if (arg == "--memetic" && i + 1 < argc) {
            memetic_steps = std::stoull(argv[++i]);
        } else if (arg == "--mutation-rate" && i + 1 < argc) {
            mutation_rate = std::stod(argv[++i]);
        } else if (arg == "--generations" && i + 1 < argc) {
            generations = std::stoull(argv[++i]);
        } else if (arg.rfind("--", 0) != 0 && tsp_path_str.empty()) {
            tsp_path_str = arg;
        }
    }

    if (tsp_path_str.empty()) {
        std::cerr << "Error: No TSP file specified.\n";
        print_usage(argv[0]);
        return 1;
    }

    try {
        std::cout << "Loading dataset: " << tsp_path_str << " ...\n";
        auto instance = tsp::io::TSPLoader::load_from_file(tsp_path_str);
        std::cout << "Loaded instance '" << instance.name()
                  << "' with " << instance.dimension() << " vertices.\n";

        const auto& dist = instance.distance_matrix();

        // 1. Initial solution
        tsp::core::Tour initial_tour;
        if (init_choice == "random") {
            std::mt19937_64 rng(seed);
            initial_tour = tsp::core::Tour::create_random(instance.dimension(), rng);
        } else {
            initial_tour = tsp::heuristics::MST::create_2approx_tour(dist);
        }

        const double init_cost = initial_tour.calculate_cost(dist);
        std::cout << "Initial tour (" << init_choice << ") cost: " << init_cost << "\n";

        if (solver_choice == "mst") {
            std::cout << "MST 2-approx complete.\n";
            return 0;
        }

        // 2. Select and configure solver
        std::unique_ptr<tsp::solvers::ITSPSolver> solver;

        if (solver_choice == "sa") {
            tsp::solvers::SimulatedAnnealingConfig cfg;
            if (alpha > 0.0) cfg.alpha = alpha;
            if (beta > 0.0) cfg.beta = beta;
            if (gamma > 0.0) cfg.gamma = gamma;
            if (delta > 0.0) cfg.delta = delta;
            cfg.seed = seed;
            solver = std::make_unique<tsp::solvers::SimulatedAnnealing>(cfg);
        } else if (solver_choice == "ts") {
            tsp::solvers::TabuSearchConfig cfg;
            if (alpha > 0.0) cfg.alpha = alpha;
            if (beta > 0.0) cfg.beta = beta;
            cfg.sample_size = sample_size;
            cfg.seed = seed;
            solver = std::make_unique<tsp::solvers::TabuSearch>(cfg);
        } else if (solver_choice == "ga") {
            tsp::solvers::GeneticAlgorithmConfig cfg;
            if (crossover_str == "pmx") cfg.crossover = tsp::solvers::CrossoverType::PMX;
            else if (crossover_str == "cx") cfg.crossover = tsp::solvers::CrossoverType::CX;
            else cfg.crossover = tsp::solvers::CrossoverType::OX;

            if (mutation_str == "swap") cfg.mutation = tsp::solvers::MutationType::Swap;
            else if (mutation_str == "invert") cfg.mutation = tsp::solvers::MutationType::Invert;
            else cfg.mutation = tsp::solvers::MutationType::Insert;

            cfg.islands = islands;
            cfg.population_per_island = pop_size;
            cfg.migration_interval = migration_interval;
            cfg.memetic_steps = memetic_steps;
            cfg.mutation_rate = mutation_rate;
            cfg.generations = generations;
            cfg.seed = seed;

            solver = std::make_unique<tsp::solvers::GeneticAlgorithm>(cfg);
        } else {
            tsp::solvers::LocalSearchConfig cfg;
            if (solver_choice == "ls_first") {
                cfg.type = tsp::solvers::LocalSearchType::FirstImprovement;
            } else {
                cfg.type = tsp::solvers::LocalSearchType::BestImprovement;
            }
            solver = std::make_unique<tsp::solvers::LocalSearch>(cfg);
        }

        std::cout << "Running solver: " << solver->name() << " ...\n";
        auto result = solver->solve(instance, initial_tour);

        std::cout << "\n================ RESULT ================\n"
                  << "Best Cost:       " << result.best_cost << "\n"
                  << "Improvement:     " << (init_cost - result.best_cost)
                  << " (" << ((init_cost - result.best_cost) / init_cost * 100.0) << "%)\n"
                  << "Iterations:      " << result.iterations << "\n"
                  << "Duration:        " << result.duration.count() << " s\n"
                  << "========================================\n";

        if (!export_prefix.empty()) {
            std::filesystem::create_directories("analysis/results");
            std::string tour_csv = "analysis/results/" + export_prefix + "_tour.csv";
            std::string conv_csv = "analysis/results/" + export_prefix + "_convergence.csv";

            tsp::io::CSVExporter::export_tour(result.best_tour, dist, tour_csv);
            tsp::io::CSVExporter::export_convergence(result.history_cost, conv_csv);
            std::cout << "Exported results to " << tour_csv << " and " << conv_csv << "\n";
        }

        return 0;
    } catch (const std::exception& ex) {
        std::cerr << "Fatal Error: " << ex.what() << "\n";
        return 1;
    }
}
