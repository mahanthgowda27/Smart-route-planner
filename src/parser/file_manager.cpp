#include "route_planner/parser/file_manager.h"
#include <fstream>
#include <sstream>
#include <iostream>

namespace RoutePlanner {

bool FileManager::loadGraphFromFile(Graph& graph, const std::string& filePath) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file \"" << filePath << "\" for reading.\n";
        return false;
    }

    std::string line;
    int lineNum = 0;
    int successfullyAdded = 0;

    while (std::getline(file, line)) {
        lineNum++;

        // Skip empty lines
        if (line.empty()) {
            continue;
        }

        // Skip comments (lines starting with # or //)
        if (line[0] == '#' || (line.size() >= 2 && line[0] == '/' && line[1] == '/')) {
            continue;
        }

        std::stringstream ss(line);
        std::string from;
        std::string to;
        int weight;

        // Parse: from to weight
        if (!(ss >> from >> to >> weight)) {
            std::cerr << "Format Error [Line " << lineNum << "]: Expected '<from> <to> <weight>', got: \"" << line << "\"\n";
            continue;
        }

        // Check for any extra unexpected tokens on the same line
        std::string extra;
        if (ss >> extra) {
            std::cerr << "Format Error [Line " << lineNum << "]: Extra parameters found at end of line: \"" << line << "\"\n";
            continue;
        }

        // Validate weight (must be non-negative)
        if (weight < 0) {
            std::cerr << "Validation Error [Line " << lineNum << "]: Road weight cannot be negative (got " << weight << "). Skipping.\n";
            continue;
        }

        // Successfully parsed line; add road to graph
        graph.addRoad(from, to, weight);
        successfullyAdded++;
    }

    file.close();

    if (successfullyAdded == 0) {
        std::cerr << "Warning: No valid roads were added from file \"" << filePath << "\".\n";
        return false;
    }

    std::cout << "Successfully parsed and loaded " << successfullyAdded << " roads from \"" << filePath << "\".\n";
    return true;
}

} // namespace RoutePlanner
