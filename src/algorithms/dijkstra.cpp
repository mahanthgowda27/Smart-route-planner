#include "route_planner/algorithms/dijkstra.h"
#include <queue>
#include <unordered_map>
#include <iostream>
#include <algorithm>
#include <limits>

namespace RoutePlanner {
namespace Algorithms {

DijkstraResult findShortestPathDijkstra(const Graph& graph, const std::string& start, const std::string& end) {
    const auto& adjacencyList = graph.getAdjacencyList();

    // Boundary checks: verify nodes exist in the network
    if (adjacencyList.find(start) == adjacencyList.end()) {
        std::cerr << "Dijkstra Error: Start location \"" << start << "\" not found in graph.\n";
        return { {}, -1, false };
    }
    if (adjacencyList.find(end) == adjacencyList.end()) {
        std::cerr << "Dijkstra Error: Destination location \"" << end << "\" not found in graph.\n";
        return { {}, -1, false };
    }

    // Min-Heap structure: stores pairs of (cumulative_distance, node_name)
    // std::greater comparison makes priority_queue act as a Min-Heap
    using DistNodePair = std::pair<int, std::string>;
    std::priority_queue<DistNodePair, std::vector<DistNodePair>, std::greater<DistNodePair>> minHeap;

    // Map to track shortest found distance to each node
    std::unordered_map<std::string, int> distances;
    
    // Map to track predecessor parent of each node to reconstruct the path
    std::unordered_map<std::string, std::string> parents;

    // Initialize source node
    distances[start] = 0;
    minHeap.push({0, start});

    bool found = false;

    while (!minHeap.empty()) {
        auto topPair = minHeap.top();
        minHeap.pop();
        
        int currentDist = topPair.first;
        const std::string& current = topPair.second;

        // If we reached the destination, we can stop early (optimality is guaranteed by Min-Heap property)
        if (current == end) {
            found = true;
            break;
        }

        // Skip outdated duplicate entries in the priority queue
        if (currentDist > distances[current]) {
            continue;
        }

        // Iterate through all connected roads (edges) of the current node
        auto it = adjacencyList.find(current);
        if (it != adjacencyList.end()) {
            const auto& neighbors = it->second;
            for (const auto& edge : neighbors) {
                const std::string& neighbor = edge.first;
                int weight = edge.second;

                int newDist = currentDist + weight;

                // If neighbor hasn't been visited (infinite distance) or a shorter path is found:
                auto distIt = distances.find(neighbor);
                if (distIt == distances.end() || newDist < distIt->second) {
                    distances[neighbor] = newDist;
                    parents[neighbor] = current;
                    minHeap.push({newDist, neighbor});
                }
            }
        }
    }

    // Path Reconstruction
    if (!found || distances.find(end) == distances.end()) {
        return { {}, -1, false };
    }

    std::vector<std::string> shortestPath;
    std::string curr = end;
    while (curr != start) {
        shortestPath.push_back(curr);
        curr = parents[curr];
    }
    shortestPath.push_back(start);
    std::reverse(shortestPath.begin(), shortestPath.end());

    return { shortestPath, distances[end], true };
}

} // namespace Algorithms
} // namespace RoutePlanner
