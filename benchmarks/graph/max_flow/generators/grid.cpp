// Repository: Library3372
// File: benchmarks/graph/max_flow/generators/grid.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/max_flow/generators/grid.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <cstdlib>
#include <iostream>
#include <random>

#include "library3372/internal/hash/hash_combine.hpp"

int main(int, char* argv[]) {
  int h = std::atoi(argv[1]);
  int w = std::atoi(argv[2]);
  long long max_cap = std::atoll(argv[3]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n = h * w;
  int m = h * (w - 1) + (h - 1) * w;

  unsigned long long seed = 0xa4093822299f31d0ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)h);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)w);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)max_cap);
  std::mt19937_64 rng(seed);
  std::uniform_int_distribution<long long> cdist(1, max_cap);

  std::cout << n << ' ' << m << " 0 " << (n - 1) << '\n';
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      int u = r * w + c;
      if (c + 1 < w) {
        std::cout << u << ' ' << (u + 1) << ' ' << cdist(rng) << '\n';
      }
      if (r + 1 < h) {
        std::cout << u << ' ' << (u + w) << ' ' << cdist(rng) << '\n';
      }
    }
  }
  return 0;
}
