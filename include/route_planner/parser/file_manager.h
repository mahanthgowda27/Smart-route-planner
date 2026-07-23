#pragma once

#include "route_planner/graph/graph.h"
#include <string>

namespace RoutePlanner {

/**
 * @class FileManager
 * @brief Handles file I/O operations for loading maps.
 * 
 * Provides static methods to load road networks from plain text files,
 * ensuring robust formatting validation and error handling.
 */
class FileManager {
public:
    /**
     * @brief Parses a road file and builds the graph structure.
     * 
     * Expects space-separated lines containing:
     * <from_location> <to_location> <weight>
     * Example:
     * A B 5
     * 
     * Handles invalid inputs, wrong column numbers, non-integer weights,
     * negative weights, blank lines, and comments (starting with '#').
     * 
     * @param graph The target Graph object to populate.
     * @param filePath Path to the input roads text file.
     * @return true if the file was loaded successfully and at least one road was added, false otherwise.
     */
    static bool loadGraphFromFile(Graph& graph, const std::string& filePath);
};

} // namespace RoutePlanner
