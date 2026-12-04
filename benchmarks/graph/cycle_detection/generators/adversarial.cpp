// Repository: Library3372
// File: benchmarks/graph/cycle_detection/generators/adversarial.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/cycle_detection/generators/adversarial.cpp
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
  int mode = std::atoi(argv[3]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0x9e3779b97f4a7c15ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)m);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)mode);
  std::mt19937_64 rng(seed);

  std::vector<int> perm(n);
  std::iota(perm.begin(), perm.end(), 0);
  std::shuffle(perm.begin(), perm.end(), rng);

  if (mode == 0) {
    // Undirected broom/comb tree of n vertices with closing edge at the end.
    int spine = n / 2;
    std::vector<std::pair<int, int>> edges;
    edges.reserve(n);
    for (int i = 0; i + 1 < spine; ++i) {
      edges.emplace_back(perm[i], perm[i + 1]);
    }
    for (int i = spine; i < n; ++i) {
      int p = (i - spine) % spine;
      edges.emplace_back(perm[p], perm[i]);
    }
    edges.emplace_back(perm[spine - 1], perm[0]);
    std::cout << n << " " << edges.size() << " 0\n";
    for (const auto& [u, v] : edges) {
      std::cout << u << " " << v << "\n";
    }
  } else if (mode == 1) {
    // Directed DAG prefix with parallel edges and one closing back edge at m-1.
    std::vector<std::pair<int, int>> edges;
    edges.reserve(m);
    for (int i = 0; i + 1 < n && (int)edges.size() + 1 < m; ++i) {
      edges.emplace_back(perm[i], perm[i + 1]);
    }
    std::uniform_int_distribution<int> vdist(0, n - 1);
    while ((int)edges.size() + 1 < m) {
      int a = vdist(rng);
      int b = vdist(rng);
      if (a == b) b = (a + 1 < n) ? a + 1 : a - 1;
      if (a > b) std::swap(a, b);
      edges.emplace_back(perm[a], perm[b]);
    }
    edges.emplace_back(perm[n - 1], perm[0]);
    std::cout << n << " " << edges.size() << " 1\n";
    for (const auto& [u, v] : edges) {
      std::cout << u << " " << v << "\n";
    }
  } else {
    // Directed DAG with self-loop at the very end.
    std::vector<std::pair<int, int>> edges;
    edges.reserve(m);
    std::uniform_int_distribution<int> vdist(0, n - 1);
    while ((int)edges.size() + 1 < m) {
      int a = vdist(rng);
      int b = vdist(rng);
      if (a == b) b = (a + 1 < n) ? a + 1 : a - 1;
      if (a > b) std::swap(a, b);
      edges.emplace_back(perm[a], perm[b]);
    }
    edges.emplace_back(perm[n - 1], perm[n - 1]);
    std::cout << n << " " << edges.size() << " 1\n";
    for (const auto& [u, v] : edges) {
      std::cout << u << " " << v << "\n";
    }
  }
  return 0;
}
