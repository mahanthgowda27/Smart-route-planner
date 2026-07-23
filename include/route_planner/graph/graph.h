#pragma once

#include <string>
#include <vector>
#include <unordered_map>
#include <utility>
#include <iostream>

namespace RoutePlanner {

/**
 * @class Graph
 * @brief Represents the road network using an adjacency list.
 * 
 * Stores locations as nodes (std::string) and road connections as weighted edges.
 * Uses the requested internal structure: std::unordered_map<std::string, std::vector<std::pair<std::string, int>>>
 */
class Graph {
private:
    // Key: Source Location Name (string)
    // Value: Vector of pairs where first is Target Location Name (string), second is Road Weight/Distance (int)
    std::unordered_map<std::string, std::vector<std::pair<std::string, int>>> adjacencyList;

    // Stores temporarily blocked roads to allow restoring them later with their original weights
    std::unordered_map<std::string, std::vector<std::pair<std::string, int>>> blockedAdjacencyList;

    /**
     * @brief Internal helper to move a road connection between active and blocked maps.
     */
    bool moveEdge(
        std::unordered_map<std::string, std::vector<std::pair<std::string, int>>>& fromMap,
        std::unordered_map<std::string, std::vector<std::pair<std::string, int>>>& toMap,
        const std::string& src, const std::string& dest
    );

public:
    /**
     * @brief Default constructor for Graph.
     */
    Graph() = default;

    /**
     * @brief Default destructor for Graph.
     */
    ~Graph() = default;

    /**
     * @brief Adds a road (edge) between two locations.
     * 
     * If the location does not exist in the graph, it will be added.
     * If the connection already exists, it updates the weight.
     * 
     * @param from Source location name.
     * @param to Destination location name.
     * @param weight Distance or travel time (must be non-negative).
     * @param bidirectional If true, creates a symmetric connection from 'to' to 'from'.
     */
    void addRoad(const std::string& from, const std::string& to, int weight, bool bidirectional = true);

    /**
     * @brief Removes a road (edge) between two locations.
     * 
     * Does not delete the location node itself, only the connecting road.
     * 
     * @param from Source location name.
     * @param to Destination location name.
     * @param bidirectional If true, removes the symmetric connection from 'to' to 'from'.
     * @return true if the road was successfully found and removed, false otherwise.
     */
    bool removeRoad(const std::string& from, const std::string& to, bool bidirectional = true);

    /**
     * @brief Prints the entire graph layout to standard output.
     * 
     * Displays all locations and their outgoing roads with weights.
     */
    void displayGraph() const;

    /**
     * @brief Searches for a location by name.
     * 
     * Displays details of the location and its direct neighbors if found.
     * 
     * @param name The location name to search for.
     * @return true if the location exists in the graph, false otherwise.
     */
    bool searchLocation(const std::string& name) const;

    /**
     * @brief Temporarily blocks a road between two locations.
     * 
     * Moves the road connection from the active adjacencyList to a blocked list,
     * so that route finding algorithms (like Dijkstra) will bypass it.
     * 
     * @param from Source location name.
     * @param to Destination location name.
     * @param bidirectional If true, blocks the connection in both directions.
     * @return true if the road was found and blocked, false otherwise.
     */
    bool blockRoad(const std::string& from, const std::string& to, bool bidirectional = true);

    /**
     * @brief Restores a previously blocked road back into the network.
     * 
     * Moves the road connection from the blocked list back to the active adjacencyList.
     * 
     * @param from Source location name.
     * @param to Destination location name.
     * @param bidirectional If true, restores the connection in both directions.
     * @return true if the road was found in blocked list and restored, false otherwise.
     */
    bool restoreRoad(const std::string& from, const std::string& to, bool bidirectional = true);

    /**
     * @brief Provides read-only access to the underlying adjacency list.
     * 
     * Useful for algorithms (like Dijkstra) and testing assertions.
     * 
     * @return const reference to the adjacency list map.
     */
    const std::unordered_map<std::string, std::vector<std::pair<std::string, int>>>& getAdjacencyList() const;
};

} // namespace RoutePlanner
