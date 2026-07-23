# Smart Route Planner using Graph Algorithms

A modular, high-performance, and interview-ready C++17 routing engine that simulates real-world navigation systems. This project supports map loading, location searches, graph traversals, shortest path calculation using a Min-Heap-based Dijkstra algorithm, and dynamic roadblock/traffic detour simulations.

---

## 🚀 Project Overview

The **Smart Route Planner** represents road networks as weighted directed graphs where nodes represent cities/intersections and edges represent roadways (defined by distance or travel time weights). Built with **Modern C++17**, the project demonstrates clean Object-Oriented Programming (OOP) patterns, robust file I/O operations, input sanitization, and industry-standard separation of concerns.

---

## ✨ Features

*   **Robust Map Parser**: Loads map definitions dynamically from plain text files, ignoring comments and whitespaces, and reporting line-by-line formatting/validation anomalies.
*   **Graph Traversals**: Includes Breadth-First Search (BFS) and Depth-First Search (DFS) algorithms to map connected components and network spans.
*   **Optimal Pathfinding**: Implements Dijkstra's algorithm to calculate the absolute shortest path between two points.
*   **Dynamic Roadblock Simulation**: Simulates real-time traffic accidents or construction delays. Users can temporarily "block" a road (disabling it from calculations) and run Dijkstra again to find detours. Blocked roads can be "restored" to reactivate original pathways.
*   **Interactive CLI Dashboard**: Robust console interface that handles bad inputs (e.g. letters in numeric fields, trailing characters) without crashing.

---

## 📁 Folder Structure

```text
smart_route_planner/
├── CMakeLists.txt                  # Top-level build configuration
├── data/                           # Map datasets
│   └── roads.txt                   # 20-city US highway network data
├── include/                        # Public headers
│   └── route_planner/
│       ├── graph/
│       │   └── graph.h             # Graph class definition
│       ├── parser/
│       │   └── file_manager.h      # FileManager definition
│       └── algorithms/
│           ├── bfs.h               # BFS traversal definition
│           ├── dfs.h               # DFS traversal definition
│           └── dijkstra.h          # Dijkstra definition
├── src/                            # Source implementations
│   ├── graph/
│   │   └── graph.cpp
│   ├── parser/
│   │   └── file_manager.cpp
│   ├── algorithms/
│   │   ├── bfs.cpp
│   │   ├── dfs.cpp
│   │   └── dijkstra.cpp
│   └── main.cpp                    # CLI Dashboard interface
└── README.md                       # Documentation
```

---

## 🧠 Algorithms Used

1.  **Dijkstra's Algorithm**: Utilized for single-source shortest path computation. Leverages a min-priority queue (Min-Heap) to resolve the next closest unvisited node.
2.  **Breadth-First Search (BFS)**: Traverses the network level-by-level using an STL queue to map network proximity layers.
3.  **Depth-First Search (DFS)**: Recursive implementation exploring as deep as possible along each branch before backtracking.

---

## 🗄️ Data Structures Used

*   **Adjacency List (`std::unordered_map<string, vector<pair<string, int>>>`)**: Used to represent the graph. The key is the source city, and the value is a vector of pairs containing the target city and edge distance.
*   **Priority Queue (`std::priority_queue` as Min-Heap)**: Stores `(distance, node_name)` pairs to extract the minimum distance node in \(\mathcal{O}(\log V)\) time.
*   **Hash Maps (`std::unordered_map`)**: Used for \(\mathcal{O}(1)\) lookups of predecessor nodes (parents) and cumulative weights.
*   **Hash Sets (`std::unordered_set`)**: Used to track visited nodes during BFS, DFS, and Dijkstra traversals.

---

## ⏱️ Time & Space Complexity

| Algorithm | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Dijkstra's Pathfinding** | \(\mathcal{O}((V + E) \log V)\) | \(\mathcal{O}(V + E)\) |
| **BFS Traversal** | \(\mathcal{O}(V + E)\) | \(\mathcal{O}(V)\) |
| **DFS Traversal** | \(\mathcal{O}(V + E)\) | \(\mathcal{O}(V)\) |

---

## 🛠️ Installation & Getting Started

### Prerequisites
*   A C++17 compliant compiler (GCC 7+, Clang 5+, or MSVC 2017+).
*   *Optional*: [CMake](https://cmake.org/) (version 3.15 or newer).

### Clone the Repository
```bash
git clone https://github.com/yourusername/smart-route-planner.git
cd smart-route-planner
```

---

## ⚙️ Compilation

### Standard Compilation (Using GCC directly)
To build the application without CMake, execute:
```bash
g++ -std=c++17 src/graph/graph.cpp src/parser/file_manager.cpp src/algorithms/bfs.cpp src/algorithms/dfs.cpp src/algorithms/dijkstra.cpp src/main.cpp -I include -o SmartRoutePlanner
```

### Build with CMake
```bash
mkdir build
cd build
cmake ..
cmake --build .
```

---

## 🏃 Execution

Run the compiled executable:
```bash
# Direct compilation output
./SmartRoutePlanner

# CMake output
./build/SmartRoutePlanner
```

---

## 📊 Sample Execution Outputs

### Shortest Path Routing (Seattle ➔ New York)
```text
Enter starting location: Seattle
Enter destination location: NewYork

Calculating optimal path...

>> Route Found!
   Total Weight/Distance: 3560
   Optimal Path:          Seattle -> SaltLakeCity -> Denver -> Minneapolis -> Chicago -> Detroit -> NewYork
```

### Detour Calculation (After Blocking Chicago-Detroit Road)
```text
Road Blocked: Connection between 'Chicago' and 'Detroit' has been temporarily disabled.

Running routing again after blocking (Chicago <-> Detroit):
Calculating optimal path...

>> Route Found!
   Total Weight/Distance: 3795
   Optimal Path:          Seattle -> SaltLakeCity -> Denver -> Dallas -> Atlanta -> Washington -> Philadelphia -> NewYork
```

---

## 🔮 Future Enhancements

*   **A\* Pathfinding Algorithm**: Integrate coordinate-based heuristics (Haversine formula) to guide search queries more efficiently.
*   **Live Traffic Updates**: Build an Observer pattern that listens to dynamic road speed limits or congestion reports.
*   **Web GUI Interface**: Compile the engine to WebAssembly (Wasm) or write a Node.js C++ Addon to connect it to an interactive Leaflet/Google Maps UI.
*   **Multi-Stop Optimizer (TSP)**: Integrate traveling salesperson approximation algorithms (e.g. 2-opt) for multi-destination routing.

---

## 🖼️ Screenshots

*Place screenshots or terminal animations showing the interactive menu and roadblock paths here.*

---

## 📄 License

Distributed under the MIT License. See `LICENSE` for details.
