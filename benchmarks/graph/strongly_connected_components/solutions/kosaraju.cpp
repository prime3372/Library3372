// Repository: Library3372
// File: benchmarks/graph/strongly_connected_components/solutions/kosaraju.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/strongly_connected_components/solutions/kosaraju.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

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
  std::vector<std::vector<int>> adj(n);
  std::vector<std::vector<int>> radj(n);
  for (const auto& e : edges) {
    adj[e.first].push_back(e.second);
    radj[e.second].push_back(e.first);
  }
  double add_sec = timer.elapsed();

  timer.reset();
  std::vector<signed char> vis(n, 0);
  std::vector<int> order;
  order.reserve(n);
  std::vector<std::pair<int, int>> stack;
  stack.reserve(n);
  for (int s = 0; s < n; ++s) {
    if (vis[s] != 0) continue;
    vis[s] = 1;
    stack.emplace_back(s, 0);
    while (!stack.empty()) {
      auto& [u, idx] = stack.back();
      if (idx < (int)adj[u].size()) {
        int v = adj[u][idx++];
        if (vis[v] == 0) {
          vis[v] = 1;
          stack.emplace_back(v, 0);
        }
      } else {
        order.push_back(u);
        stack.pop_back();
      }
    }
  }

  std::vector<int> ids(n, -1);
  int k = 0;
  std::vector<int> dfs_stk;
  dfs_stk.reserve(n);
  for (int i = n - 1; i >= 0; --i) {
    int s = order[i];
    if (ids[s] != -1) continue;
    ids[s] = k;
    dfs_stk.push_back(s);
    while (!dfs_stk.empty()) {
      int u = dfs_stk.back();
      dfs_stk.pop_back();
      for (int v : radj[u]) {
        if (ids[v] == -1) {
          ids[v] = k;
          dfs_stk.push_back(v);
        }
      }
    }
    ++k;
  }

  std::vector<std::vector<int>> gs(k);
  for (int i = 0; i < n; ++i) {
    gs[ids[i]].push_back(i);
  }
  double build_sec = timer.elapsed();

  for (const auto& e : edges) {
    if (ids[e.first] > ids[e.second]) return 1;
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
