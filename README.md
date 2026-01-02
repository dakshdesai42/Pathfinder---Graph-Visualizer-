# Pathfinder — Dijkstra Shortest-Path Visualizer (C++)

A clean C++ implementation of Dijkstra’s algorithm using an adjacency list and a min-heap priority queue. The tool reconstructs the shortest path and exports a Graphviz `.dot` file with the shortest-path edges highlighted for portfolio-ready visuals.

## Features
- Dijkstra (min-heap priority queue) on adjacency list graphs
- Path reconstruction via `parent[]`
- Early exit when destination node is settled
- Graphviz `.dot` export highlighting shortest-path edges

## Build
From the project root:

```bash
g++ -std=c++17 -O2 -Wall -Wextra -pedantic \
  src/main.cpp src/graph.cpp src/dijkstra.cpp src/dot_export.cpp \
  -o pathfinder
