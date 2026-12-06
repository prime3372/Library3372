// Repository: Library3372
// File: benchmarks/graph/cycle_detection/solutions/recursive_dfs.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/cycle_detection/solutions/recursive_dfs.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n, m, d;
  std::cin >> n >> m >> d;
  std::vector<std::pair<int, int>> edges(m);
  for (int i = 0; i < m; ++i) {
    std::cin >> edges[i].first >> edges[i].second;
  }

  library3372::internal::Timer timer;
  std::vector<std::vector<std::pair<int, int>>> adj(n);
  for (int i = 0; i < m; ++i) {
    auto [u, v] = edges[i];
    adj[u].emplace_back(v, i);
    if (d == 0) adj[v].emplace_back(u, i);
  }
  double add_sec = timer.elapsed();

  timer.reset();
  std::vector<signed char> state(n, 0);
  std::vector<int> parent_v(n, -1);
  std::vector<int> parent_e(n, -1);
  std::vector<int> cycle_v;
  std::vector<int> cycle_e;
  bool found = false;

  auto dfs = [&](auto& self, int u) -> void {
    state[u] = 1;
    for (auto [v, id] : adj[u]) {
      if (d == 0 && id == parent_e[u]) continue;
      if (state[v] == 0) {
        parent_v[v] = u;
        parent_e[v] = id;
        self(self, v);
        if (found) return;
      } else if (state[v] == 1) {
        found = true;
        cycle_v.push_back(u);
        cycle_e.push_back(id);
        int x = u;
        while (x != v) {
          cycle_e.push_back(parent_e[x]);
          x = parent_v[x];
          cycle_v.push_back(x);
        }
        std::reverse(cycle_v.begin(), cycle_v.end());
        std::reverse(cycle_e.begin(), cycle_e.end());
        return;
      }
    }
    state[u] = 2;
  };

  for (int i = 0; i < n && !found; ++i) {
    if (state[i] == 0) dfs(dfs, i);
  }
  double detect_sec = timer.elapsed();

  std::cout << "hash " << (found ? 1ULL : 0ULL) << "\n";
  std::cout << "time add " << add_sec << "\n";
  std::cout << "time detect " << detect_sec << "\n";
  return 0;
}
