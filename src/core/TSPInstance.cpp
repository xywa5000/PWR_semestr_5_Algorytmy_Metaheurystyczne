#include "tsp/core/TSPInstance.hpp"

namespace tsp::core {

TSPInstance::TSPInstance(std::string name, std::size_t dimension, std::vector<Point2D> coords)
    : name_(std::move(name)),
      dimension_(dimension),
      coords_(std::move(coords)),
      distance_matrix_(dimension_, coords_) {}

} // namespace tsp::core
