// Repository: Library3372
// File: benchmarks/graph/kruskal/solutions/library3372.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/kruskal/solutions/library3372.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <iostream>
#include <vector>

#include "library3372/graph/kruskal.hpp"
#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n, m;
  std::cin >> n >> m;
  struct InputEdge {
    int u;
    int v;
    long long w;
  };
  std::vector<InputEdge> edges(m);
  for (int i = 0; i < m; ++i) {
    std::cin >> edges[i].u >> edges[i].v >> edges[i].w;
  }

  library3372::internal::Timer timer;
  library3372::Kruskal<long long> g(n);
  for (const auto& e : edges) {
    g.add_edge(e.u, e.v, e.w);
  }
  double add_sec = timer.elapsed();

  timer.reset();
  auto res = g.build_min();
  double build_sec = timer.elapsed();

  unsigned long long ans_hash = library3372::internal::hash_combine(
      0ULL, (unsigned long long)res.edge_ids.size());
  ans_hash = library3372::internal::hash_combine(ans_hash,
                                                 (unsigned long long)res.cost);

  std::cout << "hash " << ans_hash << "\n";
  std::cout << "time add " << add_sec << "\n";
  std::cout << "time build " << build_sec << "\n";
  return 0;
}
