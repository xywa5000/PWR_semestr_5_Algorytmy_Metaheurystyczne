#pragma once

#include "tsp/core/DistanceMatrix.hpp"
#include "tsp/core/Tour.hpp"
#include <vector>

namespace tsp::heuristics {

struct MSTResult {
    std::vector<core::NodeId> parent;
    core::Distance total_weight = 0.0;
};

class MST {
public:
    /// Computes Minimum Spanning Tree using Prim's algorithm O(V^2).
    [[nodiscard]] static MSTResult compute_prim(const core::DistanceMatrix& dist);

    /// Generates a 2-approximation TSP Tour using DFS preorder traversal of the MST.
    [[nodiscard]] static core::Tour create_2approx_tour(const core::DistanceMatrix& dist);
};

} // namespace tsp::heuristics
