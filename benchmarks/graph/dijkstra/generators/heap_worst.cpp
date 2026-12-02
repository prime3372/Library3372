// Repository: Library3372
// File: benchmarks/graph/dijkstra/generators/heap_worst.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/dijkstra/generators/heap_worst.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <cassert>
#include <cstdlib>
#include <iostream>
#include <utility>
#include <vector>

int main(int argc, char* argv[]) {
  assert(argc >= 4);
  int n = std::atoi(argv[1]);
  int m = std::atoi(argv[2]);
  long long max_cost = std::atoll(argv[3]);
  assert(n >= 4 && m >= n && max_cost >= n);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  // Backbone path 0 -> 1 -> ... -> k-1 of cost 1 per step, with each node
  // relaxing nodes in [k, n) with strictly decreasing costs so later pops
  // repeatedly push better distances into the heap.
  int k = 1;
  while (k < n / 2 && (long long)k * (n - k) < m) {
    ++k;
  }
  if (k > 1 && (long long)k * (n - k) > m) --k;

  struct Edge {
    int u;
    int v;
    long long c;
  };
  std::vector<Edge> edges;
  edges.reserve(m);
  for (int i = 0; i + 1 < k; ++i) {
    edges.push_back({i, i + 1, 1});
  }
  long long step = max_cost / (k + 1);
  if (step < 2) step = 2;
  for (int i = 0; i < k && (int)edges.size() < m; ++i) {
    long long base = (long long)(k - i) * step;
    for (int j = k; j < n && (int)edges.size() < m; ++j) {
      long long jitter = (j - k) % (step / 2 + 1);
      edges.push_back({i, j, base + jitter});
    }
  }
  for (int v = k; (int)edges.size() < m; v = (v + 1 < n ? v + 1 : k)) {
    int u = v % k;
    edges.push_back({u, v, max_cost});
  }

  std::cout << n << ' ' << edges.size() << " 0\n";
  for (const auto& e : edges) {
    std::cout << e.u << ' ' << e.v << ' ' << e.c << '\n';
  }
  return 0;
}
