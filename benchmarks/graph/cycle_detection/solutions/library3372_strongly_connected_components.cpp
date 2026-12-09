// Repository: Library3372
// File: benchmarks/graph/cycle_detection/solutions/library3372_strongly_connected_components.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/cycle_detection/solutions/library3372_strongly_connected_components.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

#include "library3372/graph/strongly_connected_components.hpp"
#include "library3372/internal/chrono/timer.hpp"

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n, m, d;
  std::cin >> n >> m >> d;
  if (d == 0) {
    std::cout << "skip undirected graph\n";
    return 0;
  }

  std::vector<std::pair<int, int>> edges(m);
  for (int i = 0; i < m; ++i) {
    std::cin >> edges[i].first >> edges[i].second;
  }

  library3372::internal::Timer timer;
  library3372::StronglyConnectedComponents g(n);
  bool has_self_loop = false;
  for (const auto& [u, v] : edges) {
    g.add_edge(u, v);
    if (u == v) has_self_loop = true;
  }
  double add_sec = timer.elapsed();

  timer.reset();
  bool has_cycle = has_self_loop;
  if (!has_cycle && n > 0) {
    std::vector<int> ids = g.build_ids();
    int max_id = *std::max_element(ids.begin(), ids.end());
    has_cycle = (max_id + 1 < n);
  }
  double detect_sec = timer.elapsed();

  std::cout << "hash " << (has_cycle ? 1ULL : 0ULL) << "\n";
  std::cout << "time add " << add_sec << "\n";
  std::cout << "time detect " << detect_sec << "\n";
  return 0;
}
