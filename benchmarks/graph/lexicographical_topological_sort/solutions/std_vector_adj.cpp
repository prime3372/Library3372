// Repository: Library3372
// File: benchmarks/graph/lexicographical_topological_sort/solutions/std_vector_adj.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/lexicographical_topological_sort/solutions/std_vector_adj.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <functional>
#include <iostream>
#include <optional>
#include <queue>
#include <utility>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"

namespace {

template <typename Compare>
std::optional<std::vector<int>> kahn_heap(
    int n, const std::vector<std::vector<int>>& adj, std::vector<int> indeg) {
  std::priority_queue<int, std::vector<int>, Compare> pq;
  for (int i = 0; i < n; ++i) {
    if (indeg[i] == 0) pq.push(i);
  }
  std::vector<int> order;
  order.reserve(n);
  while (!pq.empty()) {
    int u = pq.top();
    pq.pop();
    order.push_back(u);
    for (int v : adj[u]) {
      if (--indeg[v] == 0) pq.push(v);
    }
  }
  if ((int)order.size() != n) return std::nullopt;
  return order;
}

}  // namespace

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n, m, k;
  std::cin >> n >> m >> k;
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
  std::optional<std::vector<int>> order =
      k == 0 ? kahn_heap<std::greater<int>>(n, adj, indeg)
             : kahn_heap<std::less<int>>(n, adj, indeg);
  double sort_sec = timer.elapsed();

  unsigned long long ans_hash = 0;
  if (order.has_value()) {
    ans_hash = 1;
    for (int v : *order) {
      ans_hash =
          library3372::internal::hash_combine(ans_hash, (unsigned long long)v);
    }
  }

  std::cout << "hash " << ans_hash << "\n";
  std::cout << "time add " << add_sec << "\n";
  std::cout << "time sort " << sort_sec << "\n";
  return 0;
}
