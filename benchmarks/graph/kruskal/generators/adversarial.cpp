// Repository: Library3372
// File: benchmarks/graph/kruskal/generators/adversarial.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/kruskal/generators/adversarial.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <cstdlib>
#include <iostream>
#include <random>

#include "library3372/internal/hash/hash_combine.hpp"

int main(int, char* argv[]) {
  int n = std::atoi(argv[1]);
  int m = std::atoi(argv[2]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0x517cc1b727220a95ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)m);
  std::mt19937_64 rng(seed);
  std::uniform_int_distribution<int> vdist(0, n - 2);

  // Place many light cycles on [0, n - 2] and connect vertex (n - 1) with the
  // heaviest edge so Kruskal must scan all edges before reaching 1 component.
  std::cout << n << " " << m << "\n";
  int extra = m - (n - 1);
  for (int i = 0; i < extra; ++i) {
    int u = vdist(rng);
    int v = vdist(rng);
    long long w = (long long)(extra - i) - 100000000LL;
    std::cout << u << " " << v << " " << w << "\n";
  }
  for (int i = 0; i + 2 < n; ++i) {
    std::cout << i << " " << (i + 1) << " " << (100000000LL - i) << "\n";
  }
  std::cout << (n - 2) << " " << (n - 1) << " " << 1000000000LL << "\n";
  return 0;
}
