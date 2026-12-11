// Repository: Library3372
// File: benchmarks/graph/lexicographical_topological_sort/generators/cycle.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/lexicographical_topological_sort/generators/cycle.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

#include "library3372/internal/hash/hash_combine.hpp"

int main(int, char* argv[]) {
  int n = std::atoi(argv[1]);
  int m = std::atoi(argv[2]);
  int k = std::atoi(argv[3]);
  int mode = std::atoi(argv[4]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0xa41e6d89b03c52f7ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)m);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)k);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)mode);
  std::mt19937_64 rng(seed);

  std::vector<int> perm(n);
  std::iota(perm.begin(), perm.end(), 0);
  std::shuffle(perm.begin(), perm.end(), rng);

  std::vector<std::pair<int, int>> edges;
  edges.reserve(m);

  if (mode == 0) {
    // Late cycle: vertices [0, n - 2) form a DAG, and vertices {n - 2, n - 1}
    // form a disconnected 2-cycle.
    int dag_n = n - 2;
    std::vector<int> dag_perm(dag_n);
    std::iota(dag_perm.begin(), dag_perm.end(), 0);
    std::shuffle(dag_perm.begin(), dag_perm.end(), rng);
    for (int i = 2; i < m; ++i) {
      int a = (int)(rng() % (unsigned long long)dag_n);
      int b = (int)(rng() % (unsigned long long)(dag_n - 1));
      if (b >= a) ++b;
      if (a > b) std::swap(a, b);
      edges.emplace_back(dag_perm[a], dag_perm[b]);
    }
    edges.emplace_back(n - 2, n - 1);
    edges.emplace_back(n - 1, n - 2);
  } else if (mode == 1) {
    // DAG plus a single self-loop placed at the end of edge list.
    for (int i = 0; i + 1 < m; ++i) {
      int a = (int)(rng() % (unsigned long long)n);
      int b = (int)(rng() % (unsigned long long)(n - 1));
      if (b >= a) ++b;
      if (a > b) std::swap(a, b);
      edges.emplace_back(perm[a], perm[b]);
    }
    edges.emplace_back(perm[n - 1], perm[n - 1]);
  } else {
    // Random directed graph without self-loops (contains cycles of length >= 2).
    for (int i = 0; i < m; ++i) {
      int u = (int)(rng() % (unsigned long long)n);
      int v = (int)(rng() % (unsigned long long)(n - 1));
      if (v >= u) ++v;
      edges.emplace_back(u, v);
    }
  }

  std::cout << n << " " << (int)edges.size() << " " << k << "\n";
  for (const auto& [u, v] : edges) {
    std::cout << u << " " << v << "\n";
  }
  return 0;
}
