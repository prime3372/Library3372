// Repository: Library3372
// File: benchmarks/graph/kruskal/solutions/std_sort.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/kruskal/solutions/std_sort.cpp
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
  struct Edge {
    long long w;
    int u;
    int v;
  };
  std::vector<Edge> input(m);
  for (int i = 0; i < m; ++i) {
    std::cin >> input[i].u >> input[i].v >> input[i].w;
  }

  library3372::internal::Timer timer;
  std::vector<Edge> edges;
  for (const auto& e : input) {
    edges.push_back(e);
  }
  double add_sec = timer.elapsed();

  timer.reset();
  std::sort(edges.begin(), edges.end(),
            [](const Edge& a, const Edge& b) { return a.w < b.w; });

  std::vector<int> parent(n, -1);
  auto find_root = [&](auto& self, int x) -> int {
    return parent[x] < 0 ? x : (parent[x] = self(self, parent[x]));
  };

  long long cost = 0;
  int count = 0;
  for (const Edge& e : edges) {
    int x = find_root(find_root, e.u);
    int y = find_root(find_root, e.v);
    if (x != y) {
      if (parent[x] > parent[y]) std::swap(x, y);
      parent[x] += parent[y];
      parent[y] = x;
      cost += e.w;
      ++count;
      if (count == n - 1) break;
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
