#pragma once

#include "tsp/core/TSPInstance.hpp"
#include <filesystem>
#include <string>

namespace tsp::io {

class TSPLoader {
public:
    static core::TSPInstance load_from_file(const std::filesystem::path& filepath);
};

} // namespace tsp::io
