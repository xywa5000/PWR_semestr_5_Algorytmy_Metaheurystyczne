#include "tsp/core/TSPInstance.hpp"
#include "tsp/core/Tour.hpp"
#include "tsp/io/TSPLoader.hpp"
#include "tsp/io/CSVExporter.hpp"
#include "tsp/heuristics/MST.hpp"
#include "tsp/solvers/LocalSearch.hpp"

#include <iostream>
#include <string>
#include <memory>
#include <filesystem>

void print_usage(const char* prog_name) {
    std::cout << "Usage: " << prog_name << " <path_to_tsp_file> [options]\n\n"
              << "Options:\n"
              << "  --solver <ls_best|ls_first|mst>   Select algorithm (default: ls_best)\n"
              << "  --init <mst|random>               Initial solution method (default: mst)\n"
              << "  --export <prefix>                 Export solution and convergence CSV files\n"
              << "  --help                            Display this help message\n";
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

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--help" || arg == "-h") {
            print_usage(argv[0]);
            return 0;
        } else if (arg == "--solver" && i + 1 < argc) {
            solver_choice = argv[++i];
        } else if (arg == "--init" && i + 1 < argc) {
            init_choice = argv[++i];
        } else if (arg == "--export" && i + 1 < argc) {
            export_prefix = argv[++i];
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
            std::mt19937_64 rng(1337);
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

        // 2. Configure solver
        tsp::solvers::LocalSearchConfig config;
        if (solver_choice == "ls_first") {
            config.type = tsp::solvers::LocalSearchType::FirstImprovement;
        } else {
            config.type = tsp::solvers::LocalSearchType::BestImprovement;
        }

        tsp::solvers::LocalSearch solver(config);
        std::cout << "Running solver: " << solver.name() << " ...\n";

        auto result = solver.solve(instance, initial_tour);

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
