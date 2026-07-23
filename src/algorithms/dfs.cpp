#include "route_planner/algorithms/dfs.h"
#include <unordered_set>
#include <iostream>

namespace RoutePlanner {
namespace Algorithms {

/**
 * @brief Helper function to perform recursive depth-first exploration.
 * 
 * @param adjacencyList Reference to the graph's internal adjacency representation.
 * @param current The name of the node currently being explored.
 * @param visited Set of visited node names to track traversal state.
 * @param traversalOrder Vector appending visited nodes chronologically.
 */
void performDFSRecursive(
    const std::unordered_map<std::string, std::vector<std::pair<std::string, int>>>& adjacencyList,
    const std::string& current,
    std::unordered_set<std::string>& visited,
    std::vector<std::string>& traversalOrder
) {
    // Visit current node
    visited.insert(current);
    traversalOrder.push_back(current);
    std::cout << current;

    // Fetch and traverse neighbors
    auto it = adjacencyList.find(current);
    if (it != adjacencyList.end()) {
        const auto& connections = it->second;
        for (const auto& edge : connections) {
            const std::string& neighbor = edge.first;
            if (visited.find(neighbor) == visited.end()) {
                std::cout << " -> ";
                performDFSRecursive(adjacencyList, neighbor, visited, traversalOrder);
            }
        }
    }
}

std::vector<std::string> performDFS(const Graph& graph, const std::string& startLocation) {
    const auto& adjacencyList = graph.getAdjacencyList();
    std::vector<std::string> traversalOrder;

    // Boundary check: Check if starting location exists in graph
    if (adjacencyList.find(startLocation) == adjacencyList.end()) {
        std::cout << "DFS Traversal: Source location \"" << startLocation << "\" not found in graph.\n";
        return traversalOrder;
    }

    std::unordered_set<std::string> visited;
    std::cout << "DFS Traversal Order: ";
    performDFSRecursive(adjacencyList, startLocation, visited, traversalOrder);
    std::cout << "\n";

    return traversalOrder;
}

} // namespace Algorithms
} // namespace RoutePlanner
