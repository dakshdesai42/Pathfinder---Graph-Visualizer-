#pragma once
#include "graph.hpp"
#include <vector>
#include <string>

void export_to_dot(
  const Graph& g,
  const std::string& out_path,
  int source,
  int target,
  const std::vector<int>& path_nodes
);
