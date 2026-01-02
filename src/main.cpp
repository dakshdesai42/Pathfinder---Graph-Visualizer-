#include "graph.hpp"
#include "dijkstra.hpp"
#include "dot_export.hpp"

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

static bool is_comment_or_blank(const std::string& line) {
  for (char c : line) {
    if (c == '#') return true;
    if (!std::isspace(static_cast<unsigned char>(c))) return false;
  }
  return true; // blank
}

static bool read_next_data_line(std::istream& in, std::string& outLine) {
  std::string line;
  while (std::getline(in, line)) {
    if (is_comment_or_blank(line)) continue;
    outLine = line;
    return true;
  }
  return false;
}

int main(int argc, char** argv) {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  if (argc < 2) {
    std::cerr << "Usage: " << argv[0] << " <input_file> [dot_output]\n";
    std::cerr << "Example: " << argv[0] << " data/sample.txt assets/graph.dot\n";
    return 1;
  }

  const std::string inputPath = argv[1];
  const std::string dotOut = (argc >= 3) ? argv[2] : "graph.dot";

  std::ifstream fin(inputPath);
  if (!fin) {
    std::cerr << "Error: could not open input file: " << inputPath << "\n";
    return 1;
  }

  // Parse: n m
  std::string line;
  if (!read_next_data_line(fin, line)) {
    std::cerr << "Error: missing 'n m' line.\n";
    return 1;
  }
  std::istringstream nm(line);
  int n = 0, m = 0;
  if (!(nm >> n >> m) || n <= 0 || m < 0) {
    std::cerr << "Error: invalid 'n m' line.\n";
    return 1;
  }

  // Read edges (temporarily store until we know undirected flag)
  struct RawEdge { int u, v; long long w; };
  std::vector<RawEdge> edges;
  edges.reserve(static_cast<size_t>(m));

  for (int i = 0; i < m; i++) {
    if (!read_next_data_line(fin, line)) {
      std::cerr << "Error: expected " << m << " edges, got " << i << ".\n";
      return 1;
    }
    std::istringstream es(line);
    RawEdge e{};
    if (!(es >> e.u >> e.v >> e.w)) {
      std::cerr << "Error: invalid edge line: " << line << "\n";
      return 1;
    }
    edges.push_back(e);
  }

  // Query: source target
  if (!read_next_data_line(fin, line)) {
    std::cerr << "Error: missing query line 'source target'.\n";
    return 1;
  }
  std::istringstream qs(line);
  int source = -1, target = -1;
  if (!(qs >> source >> target)) {
    std::cerr << "Error: invalid query line.\n";
    return 1;
  }

  // undirected flag
  if (!read_next_data_line(fin, line)) {
    std::cerr << "Error: missing undirected flag line (0/1).\n";
    return 1;
  }
  std::istringstream us(line);
  int undirectedFlag = 1;
  if (!(us >> undirectedFlag) || (undirectedFlag != 0 && undirectedFlag != 1)) {
    std::cerr << "Error: invalid undirected flag. Use 0 or 1.\n";
    return 1;
  }

  Graph g(n, undirectedFlag == 1);
  try {
    for (const auto& e : edges) g.add_edge(e.u, e.v, e.w);
  } catch (const std::exception& ex) {
    std::cerr << "Error building graph: " << ex.what() << "\n";
    return 1;
  }

  if (source < 0 || source >= n || target < 0 || target >= n) {
    std::cerr << "Error: source/target out of range.\n";
    return 1;
  }

  auto res = dijkstra(g, source, target);
  auto path = reconstruct_path(source, target, res.parent);

  std::cout << "===== Pathfinder: Dijkstra Shortest Path =====\n";
  std::cout << "Nodes: " << n << " | Edges: " << m
            << " | Mode: " << (g.undirected() ? "undirected" : "directed") << "\n";
  std::cout << "Query: " << source << " -> " << target << "\n\n";

  const long long INF = std::numeric_limits<long long>::max() / 4;
  if (res.dist[target] >= INF || path.empty()) {
    std::cout << "Result: UNREACHABLE\n";
    std::cout << "DOT exported to: " << dotOut << "\n";
    export_to_dot(g, dotOut, source, target, {});
    return 0;
  }

  std::cout << "Shortest distance: " << res.dist[target] << "\n";
  std::cout << "Path: ";
  for (size_t i = 0; i < path.size(); i++) {
    std::cout << path[i] << (i + 1 < path.size() ? " -> " : "");
  }
  std::cout << "\n\n";

  std::cout << "Complexity: O((V + E) log V) using adjacency list + min-heap PQ\n";
  std::cout << "DOT exported to: " << dotOut << "\n";

  export_to_dot(g, dotOut, source, target, path);
  return 0;
}
