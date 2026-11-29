#pragma once

#include "tsp/core/Types.hpp"
#include "tsp/core/DistanceMatrix.hpp"
#include <vector>
#include <random>
#include <numeric>
#include <algorithm>

namespace tsp::core {

class Tour {
public:
    Tour() = default;
    explicit Tour(std::vector<NodeId> path);
    explicit Tour(std::size_t dimension);

    [[nodiscard]] std::size_t size() const noexcept { return path_.size(); }
    [[nodiscard]] bool empty() const noexcept { return path_.empty(); }

    [[nodiscard]] NodeId& operator[](std::size_t idx) noexcept { return path_[idx]; }
    [[nodiscard]] const NodeId& operator[](std::size_t idx) const noexcept { return path_[idx]; }

    [[nodiscard]] const std::vector<NodeId>& nodes() const noexcept { return path_; }
    [[nodiscard]] std::vector<NodeId>& nodes() noexcept { return path_; }

    [[nodiscard]] Distance calculate_cost(const DistanceMatrix& dist) const;
    [[nodiscard]] bool is_valid() const;

    void apply_invert(std::size_t i, std::size_t j) noexcept;
    void apply_swap(std::size_t i, std::size_t j) noexcept;

    /// Evaluates the difference in tour cost if invert(i, j) were applied.
    /// Returns: new_cost - current_cost (negative means improvement)
    [[nodiscard]] static Distance delta_invert(
        const Tour& tour,
        const DistanceMatrix& dist,
        std::size_t i,
        std::size_t j) noexcept;

    [[nodiscard]] static Tour create_identity(std::size_t dimension);
    [[nodiscard]] static Tour create_random(std::size_t dimension, std::mt19937_64& rng);

private:
    std::vector<NodeId> path_;
};

} // namespace tsp::core
