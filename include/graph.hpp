#pragma once
#include <vector>
#include <utility>
#include <cstddef>

class Graph {
public:
  using Edge = std::pair<int, long long>; // (to, weight)

  Graph(int n = 0, bool undirected = true);

  int n() const;
  bool undirected() const;

  void add_edge(int u, int v, long long w);
  const std::vector<Edge>& neighbors(int u) const;

private:
  int n_;
  bool undirected_;
  std::vector<std::vector<Edge>> adj_;
};
