// Repository: Library3372
// File: benchmarks/graph/cycle_detection/generators/acyclic.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/cycle_detection/generators/acyclic.cpp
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
  int d = std::atoi(argv[3]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0x13198a2e03707344ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)m);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)d);
  std::mt19937_64 rng(seed);

  std::vector<int> perm(n);
  std::iota(perm.begin(), perm.end(), 0);
  std::shuffle(perm.begin(), perm.end(), rng);

  std::vector<std::pair<int, int>> edges;
  if (d == 1) {
    edges.reserve(m);
    if (n >= 2) {
      std::uniform_int_distribution<int> vdist(0, n - 1);
      for (int i = 0; i < m; ++i) {
        int a = vdist(rng);
        int b = vdist(rng);
        while (a == b) b = vdist(rng);
        if (a > b) std::swap(a, b);
        edges.emplace_back(perm[a], perm[b]);
      }
    }
  } else {
    int actual_m = std::min(m, n - 1);
    edges.reserve(actual_m);
    std::vector<int> indices(n - 1);
    std::iota(indices.begin(), indices.end(), 1);
    std::shuffle(indices.begin(), indices.end(), rng);
    for (int k = 0; k < actual_m; ++k) {
      int i = indices[k];
      std::uniform_int_distribution<int> pdist(0, i - 1);
      int p = pdist(rng);
      if ((rng() & 1ULL) != 0ULL) {
        edges.emplace_back(perm[p], perm[i]);
      } else {
        edges.emplace_back(perm[i], perm[p]);
      }
    }
    std::shuffle(edges.begin(), edges.end(), rng);
  }

  std::cout << n << " " << edges.size() << " " << d << "\n";
  for (const auto& [u, v] : edges) {
    std::cout << u << " " << v << "\n";
  }
  return 0;
}
