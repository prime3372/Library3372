// Repository: Library3372
// File: benchmarks/graph/kruskal/generators/random.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/kruskal/generators/random.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <cstdlib>
#include <iostream>
#include <random>

#include "library3372/internal/hash/hash_combine.hpp"

int main(int, char* argv[]) {
  int n = std::atoi(argv[1]);
  int m = std::atoi(argv[2]);
  long long max_w = std::atoll(argv[3]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0x3a6f9c15d824b701ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)m);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)max_w);
  std::mt19937_64 rng(seed);
  std::uniform_int_distribution<int> vdist(0, n - 1);
  std::uniform_int_distribution<long long> wdist(-max_w, max_w);

  std::cout << n << " " << m << "\n";
  for (int i = 0; i < m; ++i) {
    std::cout << vdist(rng) << " " << vdist(rng) << " " << wdist(rng) << "\n";
  }
  return 0;
}
