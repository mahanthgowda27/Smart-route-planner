#include "route_planner/graph/graph.h"
#include <algorithm>
#include <iomanip>

namespace RoutePlanner {

void Graph::addRoad(const std::string& from, const std::string& to, int weight, bool bidirectional) {
    if (weight < 0) {
        std::cerr << "Warning: Road weight cannot be negative. Automatically adjusting to 0.\n";
        weight = 0;
    }

    // Helper lambda to add or update an edge in an adjacency vector
    auto insertOrUpdateEdge = [](std::vector<std::pair<std::string, int>>& edges, const std::string& target, int wt) {
        for (auto& edge : edges) {
            if (edge.first == target) {
                edge.second = wt; // Road exists; update its weight
                return;
            }
        }
        edges.push_back({target, wt}); // Road is new; add to list
    };

    // Ensure both vertices are present in the map key-set using C++17 try_emplace
    adjacencyList.try_emplace(from);
    adjacencyList.try_emplace(to);

    // Add source -> destination
    insertOrUpdateEdge(adjacencyList[from], to, weight);

    // If bidirectional, add destination -> source
    if (bidirectional) {
        insertOrUpdateEdge(adjacencyList[to], from, weight);
    }
}

bool Graph::removeRoad(const std::string& from, const std::string& to, bool bidirectional) {
    bool removed = false;

    // Remove connection: from -> to
    auto itFrom = adjacencyList.find(from);
    if (itFrom != adjacencyList.end()) {
        auto& edges = itFrom->second;
        auto originalSize = edges.size();
        
        edges.erase(
            std::remove_if(edges.begin(), edges.end(),
                           [&to](const std::pair<std::string, int>& edge) {
                               return edge.first == to;
                           }),
            edges.end()
        );

        if (edges.size() < originalSize) {
            removed = true;
        }
    }

    // Remove connection: to -> from (if bidirectional)
    if (bidirectional) {
        auto itTo = adjacencyList.find(to);
        if (itTo != adjacencyList.end()) {
            auto& edges = itTo->second;
            edges.erase(
                std::remove_if(edges.begin(), edges.end(),
                               [&from](const std::pair<std::string, int>& edge) {
                                   return edge.first == from;
                               }),
                edges.end()
            );
        }
    }

    return removed;
}

void Graph::displayGraph() const {
    if (adjacencyList.empty()) {
        std::cout << "\n[Route Planner Graph is Empty]\n";
        return;
    }

    std::cout << "\n=============================================\n";
    std::cout << "          ROUTE PLANNER NETWORK GRAPH        \n";
    std::cout << "=============================================\n";

    for (const auto& pair : adjacencyList) {
        const auto& location = pair.first;
        const auto& connections = pair.second;
        
        std::cout << "Location: [" << location << "]\n";
        if (connections.empty()) {
            std::cout << "  * No outgoing roads/connections\n";
        } else {
            for (const auto& edge : connections) {
                const auto& dest = edge.first;
                int weight = edge.second;
                std::cout << "    --> " << std::left << std::setw(15) << dest 
                          << " | Weight (Distance/Time): " << weight << "\n";
            }
        }
        std::cout << "---------------------------------------------\n";
    }
    std::cout << "=============================================\n\n";
}

bool Graph::searchLocation(const std::string& name) const {
    auto it = adjacencyList.find(name);
    if (it == adjacencyList.end()) {
        std::cout << "Search result: Location '" << name << "' is NOT present in the road network.\n";
        return false;
    }

    std::cout << "\nSearch result: Location '" << name << "' found.\n";
    const auto& connections = it->second;
    if (connections.empty()) {
        std::cout << "  This location exists but has no roads connecting it to other nodes.\n";
    } else {
        std::cout << "  Connected roads:\n";
        for (const auto& edge : connections) {
            const auto& dest = edge.first;
            int weight = edge.second;
            std::cout << "    - Road to '" << dest << "' with weight: " << weight << "\n";
        }
    }
    std::cout << "\n";
    return true;
}

bool Graph::moveEdge(
    std::unordered_map<std::string, std::vector<std::pair<std::string, int>>>& fromMap,
    std::unordered_map<std::string, std::vector<std::pair<std::string, int>>>& toMap,
    const std::string& src, const std::string& dest
) {
    auto it = fromMap.find(src);
    if (it == fromMap.end()) {
        return false;
    }

    auto& edges = it->second;
    for (auto edgeIt = edges.begin(); edgeIt != edges.end(); ++edgeIt) {
        if (edgeIt->first == dest) {
            // Save to target map
            auto& destEdges = toMap[src];
            
            // Check if already exists in target (optional sanity check)
            bool found = false;
            for (auto& existingEdge : destEdges) {
                if (existingEdge.first == dest) {
                    existingEdge.second = edgeIt->second;
                    found = true;
                    break;
                }
            }
            if (!found) {
                destEdges.push_back(*edgeIt);
            }

            // Remove from source map
            edges.erase(edgeIt);
            return true;
        }
    }
    return false;
}

bool Graph::blockRoad(const std::string& from, const std::string& to, bool bidirectional) {
    bool blocked = false;

    // Block from -> to
    if (moveEdge(adjacencyList, blockedAdjacencyList, from, to)) {
        blocked = true;
    }

    // Block to -> from if bidirectional
    if (bidirectional) {
        moveEdge(adjacencyList, blockedAdjacencyList, to, from);
    }

    if (blocked) {
        std::cout << "Road Blocked: Connection between '" << from << "' and '" << to << "' has been temporarily disabled.\n";
    } else {
        std::cerr << "Block Warning: Active road between '" << from << "' and '" << to << "' not found.\n";
    }

    return blocked;
}

bool Graph::restoreRoad(const std::string& from, const std::string& to, bool bidirectional) {
    bool restored = false;

    // Restore from -> to
    if (moveEdge(blockedAdjacencyList, adjacencyList, from, to)) {
        restored = true;
    }

    // Restore to -> from if bidirectional
    if (bidirectional) {
        moveEdge(blockedAdjacencyList, adjacencyList, to, from);
    }

    if (restored) {
        std::cout << "Road Restored: Connection between '" << from << "' and '" << to << "' is now active again.\n";
    } else {
        std::cerr << "Restore Warning: Blocked road between '" << from << "' and '" << to << "' not found in block list.\n";
    }

    return restored;
}

const std::unordered_map<std::string, std::vector<std::pair<std::string, int>>>& Graph::getAdjacencyList() const {
    return adjacencyList;
}

} // namespace RoutePlanner
