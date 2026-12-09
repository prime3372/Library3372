// Repository: Library3372
// File: benchmarks/tree/heavy_light_decomposition_build/solutions/library3372_heavy_light_decomposition_build_root.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/tree/heavy_light_decomposition_build/solutions/library3372_heavy_light_decomposition_build_root.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <iostream>
#include <utility>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"
#include "library3372/tree/heavy_light_decomposition.hpp"

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n, m, c, q;
  std::cin >> n >> m >> c >> q;
  std::vector<std::pair<int, int>> edges(m);
  for (int i = 0; i < m; ++i) {
    std::cin >> edges[i].first >> edges[i].second;
  }
  std::vector<int> roots(c);
  for (int i = 0; i < c; ++i) {
    std::cin >> roots[i];
  }
  std::vector<std::pair<int, int>> queries(q);
  for (int i = 0; i < q; ++i) {
    std::cin >> queries[i].first >> queries[i].second;
  }

  library3372::HeavyLightDecomposition hld(n);
  for (const auto& [u, v] : edges) {
    hld.add_edge(u, v);
  }

  library3372::internal::Timer timer;
  for (int r : roots) {
    hld.build(r);
  }
  double build_sec = timer.elapsed();

  unsigned long long ans_hash = 0ULL;
  for (const auto& [u, v] : queries) {
    int cnt = 0;
    hld.path_vertex(u, v, [&](int l, int r) { cnt += r - l; });
    ans_hash =
        library3372::internal::hash_combine(ans_hash, (unsigned long long)cnt);
  }

  std::cout << "hash " << ans_hash << '\n';
  std::cout << "time total " << build_sec << '\n';
  return 0;
}
