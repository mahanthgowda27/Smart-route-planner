#include "route_planner/algorithms/bfs.h"
#include <queue>
#include <unordered_set>
#include <iostream>

namespace RoutePlanner {
namespace Algorithms {

std::vector<std::string> performBFS(const Graph& graph, const std::string& startLocation) {
    const auto& adjacencyList = graph.getAdjacencyList();
    std::vector<std::string> traversalOrder;

    // Boundary check: Check if starting location exists in graph
    if (adjacencyList.find(startLocation) == adjacencyList.end()) {
        std::cout << "BFS Traversal: Source location \"" << startLocation << "\" not found in graph.\n";
        return traversalOrder;
    }

    // Queue for BFS traversal (frontier queue)
    std::queue<std::string> frontier;
    
    // Set to keep track of visited locations to avoid infinite loops in cyclic graphs
    std::unordered_set<std::string> visited;

    // Enqueue start location
    frontier.push(startLocation);
    visited.insert(startLocation);

    std::cout << "BFS Traversal Order: ";

    while (!frontier.empty()) {
        std::string current = frontier.front();
        frontier.pop();

        traversalOrder.push_back(current);
        std::cout << current;

        // Print spacer for path presentation
        auto it = adjacencyList.find(current);
        if (it != adjacencyList.end()) {
            const auto& edges = it->second;
            for (const auto& edge : edges) {
                const std::string& neighbor = edge.first;
                if (visited.find(neighbor) == visited.end()) {
                    visited.insert(neighbor);
                    frontier.push(neighbor);
                }
            }
        }

        if (!frontier.empty()) {
            std::cout << " -> ";
        }
    }
    std::cout << "\n";

    return traversalOrder;
}

} // namespace Algorithms
} // namespace RoutePlanner
