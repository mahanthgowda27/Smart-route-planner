#include "route_planner/graph/graph.h"
#include "route_planner/parser/file_manager.h"
#include "route_planner/algorithms/bfs.h"
#include "route_planner/algorithms/dfs.h"
#include "route_planner/algorithms/dijkstra.h"
#include <iostream>
#include <string>
#include <limits>

/**
 * @brief Clears standard input streams to handle invalid inputs and trailing newlines.
 */
void clearInputStream() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

/**
 * @brief Reads a string line from standard input, cleaning up leading/trailing whitespaces.
 */
std::string readString(const std::string& prompt) {
    std::string value;
    std::cout << prompt;
    std::getline(std::cin >> std::ws, value);
    return value;
}

/**
 * @brief Safely reads an integer from standard input, re-prompting on failures.
 */
int readInt(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            clearInputStream(); // Consume the newline after the integer
            return value;
        }
        std::cout << "Invalid input. Please enter a valid integer.\n";
        clearInputStream();
    }
}

/**
 * @brief Helper to read a boolean choice via y/n query.
 */
bool readBool(const std::string& prompt) {
    char ch;
    while (true) {
        std::cout << prompt;
        if (std::cin >> ch) {
            clearInputStream(); // Consume newline
            if (ch == 'y' || ch == 'Y') return true;
            if (ch == 'n' || ch == 'N') return false;
        } else {
            clearInputStream();
        }
        std::cout << "Invalid input. Please enter 'y' or 'n'.\n";
    }
}

int main() {
    RoutePlanner::Graph graph;
    std::string defaultPath = "data/roads.txt";
    
    std::cout << "=========================================================\n";
    std::cout << "         WELCOME TO THE SMART ROUTE PLANNER              \n";
    std::cout << "=========================================================\n";
    std::cout << "Attempting to auto-load default road network from '" << defaultPath << "'...\n";
    
    if (RoutePlanner::FileManager::loadGraphFromFile(graph, defaultPath)) {
        std::cout << "Default network loaded successfully.\n";
    } else {
        std::cout << "Starting with an empty road network.\n";
    }

    int choice = 0;
    while (choice != 10) {
        std::cout << "\n====================== MAIN MENU ======================\n";
        std::cout << "1. Display Graph\n";
        std::cout << "2. Shortest Path (Dijkstra)\n";
        std::cout << "3. BFS Traversal\n";
        std::cout << "4. DFS Traversal\n";
        std::cout << "5. Add Road\n";
        std::cout << "6. Remove Road (Permanently)\n";
        std::cout << "7. Block Road (Temporarily)\n";
        std::cout << "8. Restore Road\n";
        std::cout << "9. Search Location\n";
        std::cout << "10. Exit\n";
        std::cout << "=========================================================\n";
        
        choice = readInt("Enter your choice (1-10): ");
        std::cout << "\n";

        switch (choice) {
            case 1: {
                graph.displayGraph();
                break;
            }
            case 2: {
                std::string start = readString("Enter starting location: ");
                std::string end = readString("Enter destination location: ");
                
                std::cout << "\nCalculating optimal path...\n";
                auto result = RoutePlanner::Algorithms::findShortestPathDijkstra(graph, start, end);
                
                if (result.pathExists) {
                    std::cout << "\n>> Route Found!\n";
                    std::cout << "   Total Weight/Distance: " << result.totalDistance << "\n";
                    std::cout << "   Optimal Path:          ";
                    for (size_t i = 0; i < result.path.size(); ++i) {
                        std::cout << result.path[i];
                        if (i < result.path.size() - 1) {
                            std::cout << " -> ";
                        }
                    }
                    std::cout << "\n";
                } else {
                    std::cout << "\n>> No active path exists between '" << start << "' and '" << end << "'.\n";
                }
                break;
            }
            case 3: {
                std::string start = readString("Enter starting location for BFS: ");
                RoutePlanner::Algorithms::performBFS(graph, start);
                break;
            }
            case 4: {
                std::string start = readString("Enter starting location for DFS: ");
                RoutePlanner::Algorithms::performDFS(graph, start);
                break;
            }
            case 5: {
                std::string from = readString("Enter source location: ");
                std::string to = readString("Enter destination location: ");
                int weight = readInt("Enter road weight (distance/time): ");
                bool bidirectional = readBool("Is this a bidirectional (two-way) road? (y/n): ");
                
                graph.addRoad(from, to, weight, bidirectional);
                std::cout << "Success: Road added: " << from << (bidirectional ? " <-> " : " -> ") << to << " (Weight: " << weight << ")\n";
                break;
            }
            case 6: {
                std::string from = readString("Enter source location: ");
                std::string to = readString("Enter destination location: ");
                bool bidirectional = readBool("Remove in both directions? (y/n): ");

                if (graph.removeRoad(from, to, bidirectional)) {
                    std::cout << "Success: Road removed permanently: " << from << (bidirectional ? " <-> " : " -> ") << to << "\n";
                } else {
                    std::cout << "Error: Road not found in active network.\n";
                }
                break;
            }
            case 7: {
                std::string from = readString("Enter source location: ");
                std::string to = readString("Enter destination location: ");
                bool bidirectional = readBool("Block road in both directions? (y/n): ");

                graph.blockRoad(from, to, bidirectional);
                break;
            }
            case 8: {
                std::string from = readString("Enter source location: ");
                std::string to = readString("Enter destination location: ");
                bool bidirectional = readBool("Restore road in both directions? (y/n): ");

                graph.restoreRoad(from, to, bidirectional);
                break;
            }
            case 9: {
                std::string name = readString("Enter location name to search: ");
                graph.searchLocation(name);
                break;
            }
            case 10: {
                std::cout << "Exiting Smart Route Planner. Goodbye!\n";
                break;
            }
            default: {
                std::cout << "Invalid choice. Please enter a number between 1 and 10.\n";
                break;
            }
        }
    }
    return 0;
}
