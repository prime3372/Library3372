// Repository: Library3372
// File: benchmarks/graph/dijkstra/generators/grid.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/dijkstra/generators/grid.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <cstdlib>
#include <iostream>
#include <random>

#include "library3372/internal/hash/hash_combine.hpp"

int main(int, char* argv[]) {
  int h = std::atoi(argv[1]);
  int w = std::atoi(argv[2]);
  long long max_cost = std::atoll(argv[3]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0x9e3779b97f4a7c15ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)h);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)w);
  seed =
      library3372::internal::hash_combine(seed, (unsigned long long)max_cost);
  std::mt19937_64 rng(seed);
  std::uniform_int_distribution<long long> cdist(0, max_cost);

  int n = h * w;
  int m = 2 * (h * (w - 1) + (h - 1) * w);
  std::cout << n << ' ' << m << " 0\n";

  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      int u = r * w + c;
      if (c + 1 < w) {
        int v = u + 1;
        std::cout << u << ' ' << v << ' ' << cdist(rng) << '\n';
        std::cout << v << ' ' << u << ' ' << cdist(rng) << '\n';
      }
      if (r + 1 < h) {
        int v = u + w;
        std::cout << u << ' ' << v << ' ' << cdist(rng) << '\n';
        std::cout << v << ' ' << u << ' ' << cdist(rng) << '\n';
      }
    }
  }
  return 0;
}
