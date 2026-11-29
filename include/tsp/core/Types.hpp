#pragma once

#include <cstddef>
#include <cmath>

namespace tsp::core {

using NodeId = std::size_t;
using Distance = double;

struct Point2D {
    double x = 0.0;
    double y = 0.0;

    [[nodiscard]] double distance_to(const Point2D& other) const noexcept {
        const double dx = x - other.x;
        const double dy = y - other.y;
        return std::sqrt(dx * dx + dy * dy);
    }
};

} // namespace tsp::core
