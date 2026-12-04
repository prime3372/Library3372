// Repository: Library3372
// File: benchmarks/graph/cycle_detection/generators/random.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/cycle_detection/generators/random.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <cstdlib>
#include <iostream>
#include <random>

#include "library3372/internal/hash/hash_combine.hpp"

int main(int, char* argv[]) {
  int n = std::atoi(argv[1]);
  int m = std::atoi(argv[2]);
  int d = std::atoi(argv[3]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0x243f6a8885a308d3ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)m);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)d);
  std::mt19937_64 rng(seed);
  std::uniform_int_distribution<int> vdist(0, n - 1);

  std::cout << n << " " << m << " " << d << "\n";
  for (int i = 0; i < m; ++i) {
    int u = vdist(rng);
    int v = vdist(rng);
    if (n > 1) {
      while (u == v) v = vdist(rng);
    }
    std::cout << u << " " << v << "\n";
  }
  return 0;
}
