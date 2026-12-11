// Repository: Library3372
// File: benchmarks/graph/lexicographical_topological_sort/solutions/csr_std_pq.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/lexicographical_topological_sort/solutions/csr_std_pq.cpp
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

bool build_csr(int n, const std::vector<std::pair<int, int>>& edges,
               std::vector<int>& start, std::vector<int>& elist,
               std::vector<int>& indeg) {
  int m = (int)edges.size();
  start.assign(n + 1, 0);
  indeg.assign(n, 0);
  for (int i = 0; i < m; ++i) {
    auto [u, v] = edges[i];
    if (u == v) return false;
    ++start[u + 1];
    ++indeg[v];
  }
  for (int i = 0; i < n; ++i) {
    start[i + 1] += start[i];
  }
  elist.resize(m);
  std::vector<int> cur = start;
  for (int i = 0; i < m; ++i) {
    auto [u, v] = edges[i];
    elist[cur[u]++] = v;
  }
  return true;
}

template <typename Compare>
std::optional<std::vector<int>> kahn_csr_pq(
    int n, const std::vector<std::pair<int, int>>& edges) {
  if (n == 0) return std::vector<int>{};
  std::vector<int> start;
  std::vector<int> elist;
  std::vector<int> indeg;
  if (!build_csr(n, edges, start, elist, indeg)) return std::nullopt;

  std::vector<int> init;
  init.reserve(n);
  for (int i = 0; i < n; ++i) {
    if (indeg[i] == 0) init.push_back(i);
  }
  std::priority_queue<int, std::vector<int>, Compare> pq(Compare{},
                                                         std::move(init));
  std::vector<int> order;
  order.reserve(n);
  while (!pq.empty()) {
    int u = pq.top();
    pq.pop();
    order.push_back(u);
    for (int i = start[u]; i < start[u + 1]; ++i) {
      int v = elist[i];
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
  std::vector<std::pair<int, int>> raw_edges;
  for (const auto& e : edges) {
    raw_edges.push_back(e);
  }
  double add_sec = timer.elapsed();

  timer.reset();
  std::optional<std::vector<int>> order =
      k == 0 ? kahn_csr_pq<std::greater<int>>(n, raw_edges)
             : kahn_csr_pq<std::less<int>>(n, raw_edges);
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
