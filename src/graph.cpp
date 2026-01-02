#include "graph.hpp"
#include <stdexcept>

Graph::Graph(int n, bool undirected) : n_(n), undirected_(undirected), adj_(n) {}

int Graph::n() const { return n_; }

bool Graph::undirected() const { return undirected_; }

void Graph::add_edge(int u, int v, long long w) {
  if (u < 0 || v < 0 || u >= n_ || v >= n_) {
    throw std::out_of_range("add_edge: node index out of range");
  }
  if (w < 0) {
    throw std::invalid_argument("add_edge: negative weights not allowed for Dijkstra");
  }
  adj_[u].push_back({v, w});
  if (undirected_) {
    adj_[v].push_back({u, w});
  }
}

const std::vector<Graph::Edge>& Graph::neighbors(int u) const {
  if (u < 0 || u >= n_) {
    throw std::out_of_range("neighbors: node index out of range");
  }
  return adj_[u];
}
