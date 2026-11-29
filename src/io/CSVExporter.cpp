#include "tsp/io/CSVExporter.hpp"
#include <fstream>
#include <stdexcept>

namespace tsp::io {

void CSVExporter::export_nodes(const core::TSPInstance& instance, const std::filesystem::path& path) {
    std::ofstream out(path);
    if (!out.is_open()) {
        throw std::runtime_error("Failed to create file: " + path.string());
    }

    out << "id,x,y\n";
    const auto& coords = instance.coords();
    for (std::size_t i = 0; i < coords.size(); ++i) {
        out << (i + 1) << "," << coords[i].x << "," << coords[i].y << "\n";
    }
}

void CSVExporter::export_tour(
    const core::Tour& tour,
    const core::DistanceMatrix& dist,
    const std::filesystem::path& path) {
    std::ofstream out(path);
    if (!out.is_open()) {
        throw std::runtime_error("Failed to create file: " + path.string());
    }

    out << "step,from_node,to_node,edge_cost\n";
    const std::size_t n = tour.size();
    for (std::size_t i = 0; i < n; ++i) {
        const auto u = tour[i];
        const auto v = tour[(i + 1) % n];
        out << (i + 1) << "," << (u + 1) << "," << (v + 1) << "," << dist.get(u, v) << "\n";
    }
}

void CSVExporter::export_convergence(
    const std::vector<double>& history,
    const std::filesystem::path& path) {
    std::ofstream out(path);
    if (!out.is_open()) {
        throw std::runtime_error("Failed to create file: " + path.string());
    }

    out << "iteration,best_cost\n";
    for (std::size_t i = 0; i < history.size(); ++i) {
        out << i << "," << history[i] << "\n";
    }
}

} // namespace tsp::io
