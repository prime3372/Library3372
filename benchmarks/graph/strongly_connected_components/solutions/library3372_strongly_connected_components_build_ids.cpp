// Repository: Library3372
// File: benchmarks/graph/strongly_connected_components/solutions/library3372_strongly_connected_components_build_ids.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/strongly_connected_components/solutions/library3372_strongly_connected_components_build_ids.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

#include "library3372/graph/strongly_connected_components.hpp"
#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n, m;
  std::cin >> n >> m;
  std::vector<std::pair<int, int>> edges(m);
  for (int i = 0; i < m; ++i) {
    std::cin >> edges[i].first >> edges[i].second;
  }

  library3372::internal::Timer timer;
  library3372::StronglyConnectedComponents g(n);
  for (const auto& e : edges) {
    g.add_edge(e.first, e.second);
  }
  double add_sec = timer.elapsed();

  timer.reset();
  std::vector<int> ids = g.build_ids();
  double build_sec = timer.elapsed();

  for (const auto& e : edges) {
    if (ids[e.first] > ids[e.second]) return 1;
  }

  int k = ids.empty() ? 0 : *std::max_element(ids.begin(), ids.end()) + 1;
  std::vector<std::vector<int>> gs(k);
  for (int v = 0; v < n; ++v) {
    gs[ids[v]].push_back(v);
  }

  unsigned long long groups_hash = 0;
  for (const auto& comp : gs) {
    unsigned long long gh = (unsigned long long)comp.size();
    for (int v : comp) {
      gh = library3372::internal::hash_combine(gh, (unsigned long long)v);
    }
    groups_hash += gh;
  }
  unsigned long long ans_hash =
      library3372::internal::hash_combine(0ULL, (unsigned long long)k);
  ans_hash = library3372::internal::hash_combine(ans_hash, groups_hash);

  std::cout << "hash " << ans_hash << "\n";
  std::cout << "time add " << add_sec << "\n";
  std::cout << "time build " << build_sec << "\n";
  return 0;
}
