// Repository: Library3372
// File: benchmarks/graph/topological_sort/solutions/dfs_postorder.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/topological_sort/solutions/dfs_postorder.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <iostream>
#include <optional>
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
  std::vector<std::pair<int, int>> raw_edges;
  for (const auto& e : edges) {
    raw_edges.push_back(e);
  }
  double add_sec = timer.elapsed();

  timer.reset();
  std::vector<int> start(n + 1, 0);
  for (const auto& [u, v] : raw_edges) {
    ++start[u + 1];
  }
  for (int i = 0; i < n; ++i) {
    start[i + 1] += start[i];
  }
  std::vector<int> elist(m);
  std::vector<int> cur = start;
  for (const auto& [u, v] : raw_edges) {
    elist[cur[u]++] = v;
  }

  std::vector<signed char> state(n, 0);
  std::vector<int> order;
  order.reserve(n);
  bool has_cycle = false;

  struct Frame {
    int u;
    int idx;
    int end;
  };
  std::vector<Frame> stk;
  stk.reserve(n);

  for (int root = 0; root < n && !has_cycle; ++root) {
    if (state[root] != 0) continue;
    state[root] = 1;
    stk.push_back({root, start[root], start[root + 1]});
    while (!stk.empty()) {
      Frame& f = stk.back();
      int c = f.idx;
      int end = f.end;
      bool pushed = false;
      while (c < end) {
        int v = elist[c++];
        if (state[v] == 0) {
          state[v] = 1;
          f.idx = c;
          stk.push_back({v, start[v], start[v + 1]});
          pushed = true;
          break;
        }
        if (state[v] == 1) {
          has_cycle = true;
          break;
        }
      }
      if (has_cycle) break;
      if (!pushed) {
        state[f.u] = 2;
        order.push_back(f.u);
        stk.pop_back();
      }
    }
  }
  std::optional<std::vector<int>> res;
  if (!has_cycle) {
    std::reverse(order.begin(), order.end());
    res = std::move(order);
  }
  double sort_sec = timer.elapsed();

  unsigned long long ans_hash = 0;
  if (res.has_value()) {
    if (!validate_order(n, edges, *res)) return 1;
    ans_hash = 1;
  }

  std::cout << "hash " << ans_hash << "\n";
  std::cout << "time add " << add_sec << "\n";
  std::cout << "time sort " << sort_sec << "\n";
  return 0;
}
