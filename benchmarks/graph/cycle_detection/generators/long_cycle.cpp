// Repository: Library3372
// File: benchmarks/graph/cycle_detection/generators/long_cycle.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/cycle_detection/generators/long_cycle.cpp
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
  int d = std::atoi(argv[2]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0xa4093822299f31d0ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)d);
  std::mt19937_64 rng(seed);
  std::vector<int> perm(n);
  std::iota(perm.begin(), perm.end(), 0);
  std::shuffle(perm.begin(), perm.end(), rng);

  std::vector<std::pair<int, int>> edges;
  edges.reserve(n);
  for (int i = 0; i + 1 < n; ++i) {
    edges.emplace_back(perm[i], perm[i + 1]);
  }
  edges.emplace_back(perm[n - 1], perm[0]);
  std::shuffle(edges.begin(), edges.end(), rng);

  std::cout << n << " " << edges.size() << " " << d << "\n";
  for (const auto& [u, v] : edges) {
    std::cout << u << " " << v << "\n";
  }
  return 0;
}
