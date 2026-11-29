#pragma once

#include "tsp/core/TSPInstance.hpp"
#include "tsp/core/Tour.hpp"
#include <filesystem>
#include <vector>

namespace tsp::io {

class CSVExporter {
public:
    static void export_nodes(const core::TSPInstance& instance, const std::filesystem::path& path);
    static void export_tour(
        const core::Tour& tour,
        const core::DistanceMatrix& dist,
        const std::filesystem::path& path);
    static void export_convergence(
        const std::vector<double>& history,
        const std::filesystem::path& path);
};

} // namespace tsp::io
