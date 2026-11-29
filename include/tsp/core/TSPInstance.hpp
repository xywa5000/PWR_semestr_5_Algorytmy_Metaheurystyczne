#pragma once

#include "tsp/core/Types.hpp"
#include "tsp/core/DistanceMatrix.hpp"
#include <string>
#include <vector>

namespace tsp::core {

class TSPInstance {
public:
    TSPInstance() = default;
    TSPInstance(std::string name, std::size_t dimension, std::vector<Point2D> coords);

    [[nodiscard]] const std::string& name() const noexcept { return name_; }
    [[nodiscard]] const std::string& comment() const noexcept { return comment_; }
    [[nodiscard]] std::size_t dimension() const noexcept { return dimension_; }
    [[nodiscard]] const std::vector<Point2D>& coords() const noexcept { return coords_; }
    [[nodiscard]] const DistanceMatrix& distance_matrix() const noexcept { return distance_matrix_; }

    void set_comment(std::string comment) { comment_ = std::move(comment); }

private:
    std::string name_;
    std::string comment_;
    std::size_t dimension_ = 0;
    std::vector<Point2D> coords_;
    DistanceMatrix distance_matrix_;
};

} // namespace tsp::core
