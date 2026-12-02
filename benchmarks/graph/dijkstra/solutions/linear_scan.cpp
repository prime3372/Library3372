// Repository: Library3372
// File: benchmarks/graph/dijkstra/solutions/linear_scan.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/dijkstra/solutions/linear_scan.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <iostream>
#include <utility>
#include <vector>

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

  if (n > 5000) {
    std::cout << "skip N > 5000\n";
    return 0;
  }

  library3372::internal::Timer timer;
  std::vector<std::vector<std::pair<int, long long>>> adj(n);
  for (const auto& e : raw_edges) {
    adj[e.u].emplace_back(e.v, e.c);
  }
  double build_sec = timer.elapsed();

  timer.reset();
  std::vector<long long> dist(n, kInf);
  std::vector<char> used(n, 0);
  dist[s] = 0;
  for (int iter = 0; iter < n; ++iter) {
    int u = -1;
    for (int v = 0; v < n; ++v) {
      if (used[v] == 0 && dist[v] < kInf && (u == -1 || dist[v] < dist[u])) {
        u = v;
      }
    }
    if (u == -1) break;
    used[u] = 1;
    for (const auto& [to, cost] : adj[u]) {
      long long nd = dist[u] + cost;
      if (nd < dist[to]) dist[to] = nd;
    }
  }
  double solve_sec = timer.elapsed();

  unsigned long long ans_hash = 0ULL;
  for (int v = 0; v < n; ++v) {
    unsigned long long val =
        (dist[v] == kInf) ? ~0ULL : (unsigned long long)dist[v];
    ans_hash = library3372::internal::hash_combine(ans_hash, val);
  }

  std::cout << "hash " << ans_hash << '\n';
  std::cout << "time build " << build_sec << '\n';
  std::cout << "time solve " << solve_sec << '\n';
  return 0;
}
