#pragma once

#include "route_planner/graph/graph.h"
#include <string>
#include <vector>
#include <unordered_map>

namespace RoutePlanner {
namespace Algorithms {

/**
 * @struct DijkstraResult
 * @brief Holds the output of a Dijkstra shortest path query.
 */
struct DijkstraResult {
    std::vector<std::string> path; // Sequence of nodes from start to end
    int totalDistance;             // Cumulative weight of the shortest path
    bool pathExists;               // True if a path was successfully computed
};

/**
 * @brief Computes the shortest path between two locations using Dijkstra's Algorithm.
 * 
 * Employs a Min-Heap (std::priority_queue) to greedily extract the minimum distance node.
 * Stores distances and predecessor parents in hash maps.
 * 
 * Complexity:
 * - Time Complexity: O((V + E) log V)
 *   - Each vertex is extracted from the min-heap at most once.
 *   - For each edge, we might perform a push (decrease-key approximation) in the heap, taking O(log V) time.
 * - Space Complexity: O(V + E)
 *   - The heap holds at most O(E) elements (in case of multiple updates).
 *   - The distance and parent maps hold at most V elements.
 * 
 * @param graph Reference to the populated road network.
 * @param start Start location node name.
 * @param end Destination location node name.
 * @return DijkstraResult containing path details and distance.
 */
DijkstraResult findShortestPathDijkstra(const Graph& graph, const std::string& start, const std::string& end);

} // namespace Algorithms
} // namespace RoutePlanner
