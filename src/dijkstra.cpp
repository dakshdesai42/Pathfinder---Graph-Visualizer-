#include "dijkstra.hpp"

#include <queue>
#include <utility>
#include <algorithm>

DijkstraResult dijkstra(const Graph& g, int source, int target) {
  const int n = g.n();
  const long long INF = std::numeric_limits<long long>::max() / 4;

  DijkstraResult res;
  res.dist.assign(n, INF);
  res.parent.assign(n, -1);

  using State = std::pair<long long, int>; // (distance, node)
  std::priority_queue<State, std::vector<State>, std::greater<State>> pq;

  res.dist[source] = 0;
  pq.push({0, source});

  std::vector<char> settled(n, 0);

  while (!pq.empty()) {
    auto [d, u] = pq.top();
    pq.pop();

    if (settled[u]) continue;
    settled[u] = 1;

    if (target != -1 && u == target) {
      // Early exit: once target is settled, its shortest distance is finalized.
      break;
    }

    for (const auto& [v, w] : g.neighbors(u)) {
      if (settled[v]) continue;
      if (d + w < res.dist[v]) {
        res.dist[v] = d + w;
        res.parent[v] = u;
        pq.push({res.dist[v], v});
      }
    }
  }

  return res;
}

std::vector<int> reconstruct_path(int source, int target, const std::vector<int>& parent) {
  std::vector<int> path;
  if (source < 0 || target < 0) return path;

  int cur = target;
  while (cur != -1) {
    path.push_back(cur);
    if (cur == source) break;
    cur = parent[cur];
  }

  if (path.empty() || path.back() != source) {
    return {}; // unreachable
  }

  std::reverse(path.begin(), path.end());
  return path;
}
