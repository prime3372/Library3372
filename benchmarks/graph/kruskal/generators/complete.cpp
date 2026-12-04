// Repository: Library3372
// File: benchmarks/graph/kruskal/generators/complete.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/kruskal/generators/complete.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <cstdlib>
#include <iostream>
#include <random>

#include "library3372/internal/hash/hash_combine.hpp"

int main(int, char* argv[]) {
  int n = std::atoi(argv[1]);
  long long max_w = std::atoll(argv[2]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  long long m = (long long)n * (n - 1) / 2;
  unsigned long long seed = 0x9b4e17d28c305fa6ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)max_w);
  std::mt19937_64 rng(seed);
  std::uniform_int_distribution<long long> wdist(-max_w, max_w);

  std::cout << n << " " << m << "\n";
  for (int u = 0; u < n; ++u) {
    for (int v = u + 1; v < n; ++v) {
      std::cout << u << " " << v << " " << wdist(rng) << "\n";
    }
  }
  return 0;
}
