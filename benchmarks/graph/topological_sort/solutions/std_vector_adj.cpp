// Repository: Library3372
// File: benchmarks/graph/topological_sort/solutions/std_vector_adj.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/topological_sort/solutions/std_vector_adj.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <iostream>
#include <optional>
#include <queue>
#include <utility>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"

namespace {

bool validate_order(int n, const std::vector<std::pair<int, int>>& edges,
                    const std::vector<int>& order) {
  if ((int)order.size() != n) return false;
  std::vector<int> pos(n, -1);
  for (int i = 0; i < n; ++i) {
    int v = order[i];
    if (v < 0 || v >= n || pos[v] != -1) return false;
    pos[v] = i;
  }
  for (const auto& [u, v] : edges) {
    if (pos[u] >= pos[v]) return false;
  }
  return true;
}

}  // namespace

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
  std::vector<int> indeg(n, 0);
  for (const auto& [u, v] : edges) {
    adj[u].push_back(v);
    ++indeg[v];
  }
  double add_sec = timer.elapsed();

  timer.reset();
  std::queue<int> q;
  for (int i = 0; i < n; ++i) {
    if (indeg[i] == 0) q.push(i);
  }
  std::vector<int> res;
  res.reserve(n);
  while (!q.empty()) {
    int u = q.front();
    q.pop();
    res.push_back(u);
    for (int v : adj[u]) {
      if (--indeg[v] == 0) q.push(v);
    }
  }
  std::optional<std::vector<int>> order;
  if ((int)res.size() == n) order = std::move(res);
  double sort_sec = timer.elapsed();

  unsigned long long ans_hash = 0;
  if (order.has_value()) {
    if (!validate_order(n, edges, *order)) return 1;
    ans_hash = 1;
  }

  std::cout << "hash " << ans_hash << "\n";
  std::cout << "time add " << add_sec << "\n";
  std::cout << "time sort " << sort_sec << "\n";
  return 0;
}
