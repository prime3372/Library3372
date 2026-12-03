// Repository: Library3372
// File: benchmarks/graph/scc_graph/generators/dag_and_scc.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/scc_graph/generators/dag_and_scc.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <cassert>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

int main(int argc, char* argv[]) {
  assert(argc >= 4);
  int n = std::atoi(argv[1]);
  int m = std::atoi(argv[2]);
  int mode = std::atoi(argv[3]);
  assert(n >= 2 && m >= n && (mode == 0 || mode == 1));

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  std::mt19937_64 rng(0x510e527fade682d1ULL ^ ((unsigned long long)n << 32) ^
                      ((unsigned long long)m << 4) ^ (unsigned long long)mode);

  std::vector<int> perm(n);
  std::iota(perm.begin(), perm.end(), 0);
  std::shuffle(perm.begin(), perm.end(), rng);

  std::vector<std::pair<int, int>> edges;
  edges.reserve(m);
  std::uniform_int_distribution<int> vdist(0, n - 1);

  if (mode == 0) {
    // Pure DAG (K = N).
    for (int i = 0; i < m; ++i) {
      int a = vdist(rng);
      int b = vdist(rng);
      if (a == b) b = (a + 1 < n) ? a + 1 : a - 1;
      if (a > b) std::swap(a, b);
      edges.emplace_back(perm[a], perm[b]);
    }
  } else {
    // Single giant SCC (K = 1) via Hamiltonian cycle + random edges.
    for (int i = 0; i < n; ++i) {
      edges.emplace_back(perm[i], perm[(i + 1) % n]);
    }
    while ((int)edges.size() < m) {
      edges.emplace_back(vdist(rng), vdist(rng));
    }
  }

  std::cout << n << " " << edges.size() << "\n";
  for (const auto& [u, v] : edges) {
    std::cout << u << " " << v << "\n";
  }
  return 0;
}
