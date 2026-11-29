#include "tsp/io/TSPLoader.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <algorithm>

namespace tsp::io {

static std::string trim(const std::string& str) {
    const auto first = str.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    const auto last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

core::TSPInstance TSPLoader::load_from_file(const std::filesystem::path& filepath) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open TSP file: " + filepath.string());
    }

    std::string name = filepath.stem().string();
    std::string comment;
    std::size_t dimension = 0;
    std::vector<core::Point2D> coords;

    std::string line;
    bool in_coord_section = false;

    while (std::getline(file, line)) {
        line = trim(line);
        if (line.empty()) continue;

        if (line == "NODE_COORD_SECTION") {
            in_coord_section = true;
            if (dimension > 0) {
                coords.reserve(dimension);
            }
            continue;
        }

        if (line == "EOF" || line.rfind("EOF", 0) == 0) {
            break;
        }

        if (!in_coord_section) {
            // Header parsing
            const auto colon_pos = line.find(':');
            std::string key;
            std::string value;

            if (colon_pos != std::string::npos) {
                key = trim(line.substr(0, colon_pos));
                value = trim(line.substr(colon_pos + 1));
            } else {
                std::istringstream ss(line);
                ss >> key >> value;
            }

            if (key == "NAME") {
                name = value;
            } else if (key == "COMMENT") {
                if (!comment.empty()) comment += " | ";
                comment += value;
            } else if (key == "DIMENSION") {
                dimension = std::stoull(value);
            }
        } else {
            // Coordinate parsing: <id> <x> <y>
            std::istringstream ss(line);
            std::string id_str;
            double x = 0.0;
            double y = 0.0;
            if (ss >> id_str >> x >> y) {
                coords.push_back(core::Point2D{x, y});
            }
        }
    }

    if (coords.empty()) {
        throw std::runtime_error("No coordinates found in file: " + filepath.string());
    }

    if (dimension == 0) {
        dimension = coords.size();
    }

    core::TSPInstance instance(name, dimension, std::move(coords));
    instance.set_comment(comment);
    return instance;
}

} // namespace tsp::io
