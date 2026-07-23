#pragma once

#include "route_planner/graph/graph.h"
#include <string>
#include <vector>

namespace RoutePlanner {
namespace Algorithms {

/**
 * @brief Performs a recursive Depth-First Search (DFS) traversal starting from a given location.
 * 
 * DFS explores as deep as possible along each branch before backtracking.
 * This implementation uses recursive call stack frames.
 * 
 * Complexity:
 * - Time Complexity: O(V + E)
 *   - Each vertex (V) is visited at most once.
 *   - Every outgoing edge (E) is inspected once when scanning neighbors.
 * - Space Complexity: O(V)
 *   - In the worst case (linear graph), the recursive call stack can grow to depth V.
 *   - Uses an unordered_set to track visited nodes of size at most V.
 * 
 * @param graph Reference to the populated road network.
 * @param startLocation The node name to start the traversal from.
 * @return std::vector<std::string> Traversal order of locations visited.
 */
std::vector<std::string> performDFS(const Graph& graph, const std::string& startLocation);

} // namespace Algorithms
} // namespace RoutePlanner
