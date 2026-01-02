#pragma once
#include "graph.hpp"
#include <vector>
#include <limits>

struct DijkstraResult {
  std::vector<long long> dist;
  std::vector<int> parent;
};

DijkstraResult dijkstra(const Graph& g, int source, int target = -1);
std::vector<int> reconstruct_path(int source, int target, const std::vector<int>& parent);
