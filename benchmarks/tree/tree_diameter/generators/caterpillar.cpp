// Repository: Library3372
// File: benchmarks/tree/tree_diameter/generators/caterpillar.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/tree/tree_diameter/generators/caterpillar.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <random>
#include <utility>
#include <vector>

#include "library3372/internal/hash/hash_combine.hpp"

int main(int, char* argv[]) {
  int n = std::atoi(argv[1]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0xa4093822299f31d0ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  std::mt19937_64 rng(seed);

  std::vector<int> perm(n);
  for (int i = 0; i < n; ++i) {
    perm[i] = i;
  }
  std::shuffle(perm.begin(), perm.end(), rng);

  int spine = std::max(1, n / 3);
  std::vector<std::pair<int, int>> edges;
  edges.reserve(n - 1);
  for (int i = 0; i + 1 < spine; ++i) {
    int u = perm[i];
    int v = perm[i + 1];
    if ((rng() & 1ULL) != 0ULL) std::swap(u, v);
    edges.emplace_back(u, v);
  }
  for (int i = spine; i < n; ++i) {
    int u = perm[(int)(rng() % (unsigned long long)spine)];
    int v = perm[i];
    if ((rng() & 1ULL) != 0ULL) std::swap(u, v);
    edges.emplace_back(u, v);
  }
  std::shuffle(edges.begin(), edges.end(), rng);

  std::cout << n << "\n";
  for (const auto& [u, v] : edges) {
    std::cout << u << " " << v << "\n";
  }
  return 0;
}
