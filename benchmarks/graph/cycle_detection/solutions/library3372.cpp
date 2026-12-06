// Repository: Library3372
// File: benchmarks/graph/cycle_detection/solutions/library3372.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/cycle_detection/solutions/library3372.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <iostream>
#include <optional>
#include <utility>
#include <vector>

#include "library3372/graph/cycle_detection.hpp"
#include "library3372/internal/chrono/timer.hpp"

namespace {

template <bool is_directed>
bool validate_cycle(
    int n, const std::vector<std::pair<int, int>>& edges,
    const typename library3372::CycleDetection<is_directed>::Cycle& cycle) {
  if (cycle.len < 1 || (int)cycle.vertices.size() != cycle.len ||
      (int)cycle.edges.size() != cycle.len) {
    return false;
  }
  int m = (int)edges.size();
  std::vector<signed char> used_v(n, 0);
  std::vector<signed char> used_e(m, 0);
  for (int i = 0; i < cycle.len; ++i) {
    int u = cycle.vertices[i];
    int v = cycle.vertices[(i + 1) % cycle.len];
    int e = cycle.edges[i];
    if (u < 0 || u >= n || e < 0 || e >= m) return false;
    if (used_v[u] != 0 || used_e[e] != 0) return false;
    used_v[u] = 1;
    used_e[e] = 1;
    auto [eu, ev] = edges[e];
    if constexpr (is_directed) {
      if (eu != u || ev != v) return false;
    } else {
      if (!((eu == u && ev == v) || (eu == v && ev == u))) return false;
    }
  }
  return true;
}

template <bool is_directed>
int solve(int n, const std::vector<std::pair<int, int>>& edges) {
  library3372::internal::Timer timer;
  library3372::CycleDetection<is_directed> g(n);
  for (const auto& [u, v] : edges) {
    g.add_edge(u, v);
  }
  double add_sec = timer.elapsed();

  timer.reset();
  auto cycle = g.detect();
  double detect_sec = timer.elapsed();

  if (cycle && !validate_cycle<is_directed>(n, edges, *cycle)) return 1;

  std::cout << "hash " << (cycle.has_value() ? 1ULL : 0ULL) << "\n";
  std::cout << "time add " << add_sec << "\n";
  std::cout << "time detect " << detect_sec << "\n";
  return 0;
}

}  // namespace

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n, m, d;
  std::cin >> n >> m >> d;
  std::vector<std::pair<int, int>> edges(m);
  for (int i = 0; i < m; ++i) {
    std::cin >> edges[i].first >> edges[i].second;
  }

  if (d == 1) return solve<true>(n, edges);
  return solve<false>(n, edges);
}
