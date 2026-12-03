// Repository: Library3372
// File: benchmarks/graph/kruskal/solutions/prim_pq.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/kruskal/solutions/prim_pq.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <functional>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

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
  std::vector<InputEdge> input(m);
  for (int i = 0; i < m; ++i) {
    std::cin >> input[i].u >> input[i].v >> input[i].w;
  }

  library3372::internal::Timer timer;
  std::vector<std::vector<std::pair<int, long long>>> adj(n);
  for (const auto& e : input) {
    if (e.u == e.v) continue;
    adj[e.u].emplace_back(e.v, e.w);
    adj[e.v].emplace_back(e.u, e.w);
  }
  double add_sec = timer.elapsed();

  timer.reset();
  using Entry = std::pair<long long, int>;
  std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> pq;
  std::vector<signed char> used(n, 0);
  long long cost = 0;
  int count = 0;

  for (int s = 0; s < n; ++s) {
    if (used[s] != 0) continue;
    used[s] = 1;
    for (const auto& [to, w] : adj[s]) {
      if (used[to] == 0) pq.emplace(w, to);
    }
    while (!pq.empty()) {
      auto [w, u] = pq.top();
      pq.pop();
      if (used[u] != 0) continue;
      used[u] = 1;
      cost += w;
      ++count;
      for (const auto& [to, nw] : adj[u]) {
        if (used[to] == 0) pq.emplace(nw, to);
      }
    }
  }
  double build_sec = timer.elapsed();

  unsigned long long ans_hash =
      library3372::internal::hash_combine(0ULL, (unsigned long long)count);
  ans_hash =
      library3372::internal::hash_combine(ans_hash, (unsigned long long)cost);

  std::cout << "hash " << ans_hash << "\n";
  std::cout << "time add " << add_sec << "\n";
  std::cout << "time build " << build_sec << "\n";
  return 0;
}
