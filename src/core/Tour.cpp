#include "tsp/core/Tour.hpp"
#include <unordered_set>
#include <utility>

namespace tsp::core {

Tour::Tour(std::vector<NodeId> path) : path_(std::move(path)) {}

Tour::Tour(std::size_t dimension) : path_(dimension) {
    std::iota(path_.begin(), path_.end(), 0);
}

Distance Tour::calculate_cost(const DistanceMatrix& dist) const {
    if (path_.size() < 2) return 0.0;
    Distance total = 0.0;
    const std::size_t n = path_.size();
    for (std::size_t i = 0; i < n; ++i) {
        total += dist.get(path_[i], path_[(i + 1) % n]);
    }
    return total;
}

bool Tour::is_valid() const {
    const std::size_t n = path_.size();
    std::vector<bool> seen(n, false);
    for (NodeId node : path_) {
        if (node >= n || seen[node]) {
            return false;
        }
        seen[node] = true;
    }
    return true;
}

void Tour::apply_invert(std::size_t i, std::size_t j) noexcept {
    if (i == j || path_.size() < 2) return;
    if (i > j) std::swap(i, j);
    std::reverse(path_.begin() + i, path_.begin() + j + 1);
}

void Tour::apply_swap(std::size_t i, std::size_t j) noexcept {
    if (i == j || path_.size() < 2) return;
    std::swap(path_[i], path_[j]);
}

Distance Tour::delta_invert(
    const Tour& tour,
    const DistanceMatrix& dist,
    std::size_t i,
    std::size_t j) noexcept {
    const std::size_t n = tour.size();
    if (i == j || n < 4) return 0.0;
    if (i > j) std::swap(i, j);

    // If reversing the entire tour or all except 1 edge, it's just a reversed cycle
    if (i == 0 && j == n - 1) return 0.0;

    const std::size_t prev_i = (i == 0) ? (n - 1) : (i - 1);
    const std::size_t next_j = (j + 1) % n;

    const NodeId u = tour[prev_i];
    const NodeId vi = tour[i];
    const NodeId vj = tour[j];
    const NodeId w = tour[next_j];

    // Current edges: (u, vi) and (vj, w)
    // New edges after 2-opt inversion: (u, vj) and (vi, w)
    const Distance removed_edges = dist.get(u, vi) + dist.get(vj, w);
    const Distance added_edges = dist.get(u, vj) + dist.get(vi, w);

    return added_edges - removed_edges;
}

Tour Tour::create_identity(std::size_t dimension) {
    return Tour(dimension);
}

Tour Tour::create_random(std::size_t dimension, std::mt19937_64& rng) {
    Tour tour(dimension);
    std::shuffle(tour.path_.begin(), tour.path_.end(), rng);
    return tour;
}

} // namespace tsp::core
