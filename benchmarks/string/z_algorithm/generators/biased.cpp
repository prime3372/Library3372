// Repository: Library3372
// File: benchmarks/string/z_algorithm/generators/biased.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/string/z_algorithm/generators/biased.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <cstdlib>
#include <iostream>
#include <random>

#include "library3372/internal/hash/hash_combine.hpp"

int main(int, char* argv[]) {
  int n = std::atoi(argv[1]);
  int pct_zero = std::atoi(argv[2]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0x3c6ef372fe94f82bULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed =
      library3372::internal::hash_combine(seed, (unsigned long long)pct_zero);
  std::mt19937_64 rng(seed);
  std::uniform_int_distribution<int> pct_dist(0, 99);

  std::cout << n << "\n";
  for (int i = 0; i < n; ++i) {
    if (i > 0) std::cout << ' ';
    std::cout << (pct_dist(rng) < pct_zero ? 0 : 1);
  }
  std::cout << "\n";
  return 0;
}
