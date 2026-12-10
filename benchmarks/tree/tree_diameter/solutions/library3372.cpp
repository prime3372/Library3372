// Repository: Library3372
// File: benchmarks/tree/tree_diameter/solutions/library3372.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/tree/tree_diameter/solutions/library3372.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"
#include "library3372/tree/tree_diameter.hpp"

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n;
  std::cin >> n;
  std::vector<std::pair<int, int>> edges(n - 1);
  for (int i = 0; i < n - 1; ++i) {
    std::cin >> edges[i].first >> edges[i].second;
  }

  library3372::internal::Timer timer;
  library3372::TreeDiameter td(n);
  for (const auto& [u, v] : edges) {
    td.add_edge(u, v);
  }
  td.build();
  double build_sec = timer.elapsed();

  timer.reset();
  int diam = td.diameter(0);
  std::vector<int> cs = td.centers(0);
  std::vector<int> ecc(n);
  for (int v = 0; v < n; ++v) {
    ecc[v] = td.eccentricity(v);
  }
  std::vector<std::vector<int>> gs = td.endpoint_groups(0);
  double query_sec = timer.elapsed();

  unsigned long long ans_hash = 0;
  ans_hash = library3372::internal::hash_combine(
      ans_hash, (unsigned long long)(diam + 1));
  if (cs.size() == 2 && cs[0] > cs[1]) std::swap(cs[0], cs[1]);
  ans_hash = library3372::internal::hash_combine(
      ans_hash, (unsigned long long)((int)cs.size() + 1));
  for (int c : cs) {
    ans_hash = library3372::internal::hash_combine(ans_hash,
                                                   (unsigned long long)(c + 1));
  }
  for (int v = 0; v < n; ++v) {
    ans_hash = library3372::internal::hash_combine(
        ans_hash, (unsigned long long)(ecc[v] + 1));
  }
  for (std::vector<int>& g : gs) {
    std::sort(g.begin(), g.end());
  }
  std::sort(gs.begin(), gs.end(),
            [](const std::vector<int>& a, const std::vector<int>& b) {
              return a[0] < b[0];
            });
  ans_hash = library3372::internal::hash_combine(
      ans_hash, (unsigned long long)((int)gs.size() + 1));
  for (const std::vector<int>& g : gs) {
    ans_hash = library3372::internal::hash_combine(
        ans_hash, (unsigned long long)((int)g.size() + 1));
    for (int u : g) {
      ans_hash = library3372::internal::hash_combine(
          ans_hash, (unsigned long long)(u + 1));
    }
  }

  std::cout << "hash " << ans_hash << "\n";
  std::cout << "time build " << build_sec << "\n";
  std::cout << "time query " << query_sec << "\n";
  return 0;
}
