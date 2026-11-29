#include "tsp/core/DistanceMatrix.hpp"

namespace tsp::core {

DistanceMatrix::DistanceMatrix(std::size_t dimension)
    : dimension_(dimension), matrix_(dimension * dimension, 0.0) {}

DistanceMatrix::DistanceMatrix(std::size_t dimension, const std::vector<Point2D>& points)
    : dimension_(dimension), matrix_(dimension * dimension, 0.0) {
    for (std::size_t i = 0; i < dimension_; ++i) {
        for (std::size_t j = i + 1; j < dimension_; ++j) {
            const Distance dist = points[i].distance_to(points[j]);
            matrix_[i * dimension_ + j] = dist;
            matrix_[j * dimension_ + i] = dist;
        }
    }
}

} // namespace tsp::core
