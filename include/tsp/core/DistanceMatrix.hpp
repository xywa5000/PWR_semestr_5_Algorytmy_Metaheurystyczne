#pragma once

#include "tsp/core/Types.hpp"
#include <vector>
#include <span>

namespace tsp::core {

class DistanceMatrix {
public:
    DistanceMatrix() = default;
    explicit DistanceMatrix(std::size_t dimension);
    DistanceMatrix(std::size_t dimension, const std::vector<Point2D>& points);

    [[nodiscard]] Distance get(NodeId u, NodeId v) const noexcept {
        return matrix_[u * dimension_ + v];
    }

    void set(NodeId u, NodeId v, Distance value) noexcept {
        matrix_[u * dimension_ + v] = value;
    }

    [[nodiscard]] std::size_t dimension() const noexcept {
        return dimension_;
    }

    [[nodiscard]] const std::vector<Distance>& data() const noexcept {
        return matrix_;
    }

private:
    std::size_t dimension_ = 0;
    std::vector<Distance> matrix_;
};

} // namespace tsp::core
