#pragma once

#include "route_planner/graph/graph.h"
#include <string>
#include <vector>

namespace RoutePlanner {
namespace Algorithms {

/**
 * @brief Performs a Breadth-First Search (BFS) traversal starting from a given location.
 * 
 * BFS explores nodes level-by-level. It is commonly used for finding the shortest path 
 * in unweighted graphs, or traversing networks in order of proximity from a source.
 * 
 * Complexity:
 * - Time Complexity: O(V + E)
 *   - Each vertex (V) is added to the queue at most once.
 *   - Every outgoing edge (E) is inspected once when scanning neighbors.
 * - Space Complexity: O(V)
 *   - Requires an STL queue and a visited set containing at most V nodes.
 * 
 * @param graph Reference to the populated road network.
 * @param startLocation The node name to start the traversal from.
 * @return std::vector<std::string> Traversal order of locations visited.
 */
std::vector<std::string> performBFS(const Graph& graph, const std::string& startLocation);

} // namespace Algorithms
} // namespace RoutePlanner
