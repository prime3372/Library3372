// Repository: Library3372
// File: benchmarks/graph/cycle_detection/solutions/iterative_dfs.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/cycle_detection/solutions/iterative_dfs.cpp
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
    if (d == 0 && u != v) adj[v].emplace_back(u, i);
  }
  double add_sec = timer.elapsed();

  timer.reset();
  std::vector<signed char> state(n, 0);
  std::vector<int> parent_v(n, -1);
  std::vector<int> parent_e(n, -1);
  std::vector<int> it(n, 0);
  std::vector<int> stack;
  stack.reserve(n);
  bool found = false;

  for (int s = 0; s < n && !found; ++s) {
    if (state[s] != 0) continue;
    state[s] = 1;
    stack.push_back(s);
    while (!stack.empty() && !found) {
      int u = stack.back();
      if (it[u] == (int)adj[u].size()) {
        state[u] = 2;
        stack.pop_back();
        continue;
      }
      auto [v, id] = adj[u][it[u]++];
      if (d == 0 && id == parent_e[u]) continue;
      if (state[v] == 0) {
        parent_v[v] = u;
        parent_e[v] = id;
        state[v] = 1;
        stack.push_back(v);
      } else if (state[v] == 1) {
        found = true;
      }
    }
  }
  double detect_sec = timer.elapsed();

  std::cout << "hash " << (found ? 1ULL : 0ULL) << "\n";
  std::cout << "time add " << add_sec << "\n";
  std::cout << "time detect " << detect_sec << "\n";
  return 0;
}
