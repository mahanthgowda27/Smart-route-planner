cmake_minimum_required(VERSION 3.15)
project(SmartRoutePlanner LANGUAGES CXX)

# Require C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Add include directory
include_directories(include)

# Source files for the executable
set(SOURCES
    src/graph/graph.cpp
    src/parser/file_manager.cpp
    src/algorithms/bfs.cpp
    src/algorithms/dfs.cpp
    src/algorithms/dijkstra.cpp
    src/main.cpp
)

# Create executable
add_executable(SmartRoutePlanner ${SOURCES})

# Target-specific compile options (enable warnings for interview-ready standard)
if(MSVC)
    target_compile_options(SmartRoutePlanner PRIVATE /W4 /WX)
else()
    target_compile_options(SmartRoutePlanner PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()
