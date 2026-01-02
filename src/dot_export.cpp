#include "dot_export.hpp"
#include <fstream>
#include <set>
#include <utility>

static std::set<std::pair<int,int>> make_path_edge_set(const std::vector<int>& path_nodes, bool undirected) {
  std::set<std::pair<int,int>> edges;
  if (path_nodes.size() < 2) return edges;

  for (size_t i = 0; i + 1 < path_nodes.size(); i++) {
    int a = path_nodes[i];
    int b = path_nodes[i + 1];
    if (undirected && a > b) std::swap(a, b);
    edges.insert({a, b});
  }
  return edges;
}

void export_to_dot(
  const Graph& g,
  const std::string& out_path,
  int source,
  int target,
  const std::vector<int>& path_nodes
) {
  std::ofstream out(out_path);
  if (!out) return;

  const bool undirected = g.undirected();
  const char* graphType = undirected ? "graph" : "digraph";
  const char* edgeOp = undirected ? "--" : "->";

  auto pathEdges = make_path_edge_set(path_nodes, undirected);

  out << graphType << " G {\n";
  out << "  rankdir=LR;\n";
  out << "  bgcolor=\"transparent\";\n";
  out << "  node [shape=circle, fontname=\"JetBrains Mono\", style=filled, fillcolor=\"#12131a\", color=\"#777777\", fontcolor=\"#e7e7ee\"];\n";
  out << "  edge [fontname=\"JetBrains Mono\", color=\"#888888\", fontcolor=\"#e7e7ee\"];\n\n";

  // Node styling for source/target
  for (int i = 0; i < g.n(); i++) {
    if (i == source) {
      out << "  " << i << " [label=\"" << i << "\\nsource\", color=\"#aaaaaa\", penwidth=2];\n";
    } else if (i == target) {
      out << "  " << i << " [label=\"" << i << "\\ntarget\", color=\"#aaaaaa\", penwidth=2];\n";
    } else {
      out << "  " << i << " [label=\"" << i << "\"];\n";
    }
  }
  out << "\n";

  // Avoid duplicate undirected edges in output
  std::set<std::pair<int,int>> printed;

  for (int u = 0; u < g.n(); u++) {
    for (const auto& [v, w] : g.neighbors(u)) {
      int a = u, b = v;
      if (undirected) {
        if (a > b) std::swap(a, b);
        if (printed.count({a, b})) continue;
        printed.insert({a, b});
      }

      bool onPath = false;
      if (undirected) {
        int x = a, y = b;
        onPath = pathEdges.count({x, y}) > 0;
      } else {
        // directed: path edges are (u->v) as they appear in path_nodes
        // we stored as-is in make_path_edge_set only for undirected; for directed we check explicitly:
        for (size_t i = 0; i + 1 < path_nodes.size(); i++) {
          if (path_nodes[i] == u && path_nodes[i + 1] == v) { onPath = true; break; }
        }
      }

      if (onPath) {
        out << "  " << u << " " << edgeOp << " " << v
            << " [label=\"" << w << "\", color=\"#e7e7ee\", penwidth=3];\n";
      } else {
        out << "  " << u << " " << edgeOp << " " << v
            << " [label=\"" << w << "\"];\n";
      }
    }
  }

  out << "}\n";
}
