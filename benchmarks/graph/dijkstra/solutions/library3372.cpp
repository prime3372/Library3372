// Repository: Library3372
// File: benchmarks/graph/dijkstra/solutions/library3372.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/dijkstra/solutions/library3372.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <iostream>
#include <vector>

#include "library3372/graph/dijkstra.hpp"
#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"

namespace {

struct RawEdge {
  int u;
  int v;
  long long c;
};

constexpr long long kInf = 4000000000000000000LL;

}  // namespace

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n, m, s;
  std::cin >> n >> m >> s;
  std::vector<RawEdge> raw_edges(m);
  for (int i = 0; i < m; ++i) {
    std::cin >> raw_edges[i].u >> raw_edges[i].v >> raw_edges[i].c;
  }

  library3372::internal::Timer timer;
  library3372::Dijkstra<true, long long, kInf> g(n);
  for (const auto& e : raw_edges) {
    g.add_edge(e.u, e.v, e.c);
  }
  double build_sec = timer.elapsed();

  timer.reset();
  auto res = g.solve(s);
  double solve_sec = timer.elapsed();

  unsigned long long ans_hash = 0ULL;
  for (int v = 0; v < n; ++v) {
    unsigned long long val =
        (res.dist[v] == kInf) ? ~0ULL : (unsigned long long)res.dist[v];
    ans_hash = library3372::internal::hash_combine(ans_hash, val);
  }

  std::cout << "hash " << ans_hash << '\n';
  std::cout << "time build " << build_sec << '\n';
  std::cout << "time solve " << solve_sec << '\n';
  return 0;
}
