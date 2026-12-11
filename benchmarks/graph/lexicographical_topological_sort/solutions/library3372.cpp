// Repository: Library3372
// File: benchmarks/graph/lexicographical_topological_sort/solutions/library3372.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/lexicographical_topological_sort/solutions/library3372.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <iostream>
#include <optional>
#include <utility>
#include <vector>

#include "library3372/graph/lexicographical_topological_sort.hpp"
#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n, m, k;
  std::cin >> n >> m >> k;
  std::vector<std::pair<int, int>> edges(m);
  for (int i = 0; i < m; ++i) {
    std::cin >> edges[i].first >> edges[i].second;
  }

  library3372::internal::Timer timer;
  library3372::LexicographicalTopologicalSort ts(n);
  for (const auto& [u, v] : edges) {
    ts.add_edge(u, v);
  }
  double add_sec = timer.elapsed();

  timer.reset();
  std::optional<std::vector<int>> order =
      k == 0 ? ts.sort_min() : ts.sort_max();
  double sort_sec = timer.elapsed();

  unsigned long long ans_hash = 0;
  if (order.has_value()) {
    ans_hash = 1;
    for (int v : *order) {
      ans_hash =
          library3372::internal::hash_combine(ans_hash, (unsigned long long)v);
    }
  }

  std::cout << "hash " << ans_hash << "\n";
  std::cout << "time add " << add_sec << "\n";
  std::cout << "time sort " << sort_sec << "\n";
  return 0;
}
