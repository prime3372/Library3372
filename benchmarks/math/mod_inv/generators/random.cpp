// Repository: Library3372
// File: benchmarks/math/mod_inv/generators/random.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/mod_inv/generators/random.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <cstdlib>
#include <iostream>
#include <random>

#include "library3372/internal/hash/hash_combine.hpp"

int main(int, char* argv[]) {
  int m = std::atoi(argv[1]);
  int n = std::atoi(argv[2]);
  int k = std::atoi(argv[3]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0x9e3779b97f4a7c15ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)m);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)k);
  std::mt19937_64 rng(seed);
  std::uniform_int_distribution<int> a_dist(1, m - 1);
  std::uniform_int_distribution<int> c_dist(0, m - 1);

  std::cout << m << ' ' << n << ' ' << k << '\n';
  for (int i = 0; i < n; ++i) {
    if (i > 0) std::cout << ' ';
    std::cout << a_dist(rng);
  }
  std::cout << '\n';
  for (int i = 0; i < n; ++i) {
    if (i > 0) std::cout << ' ';
    std::cout << c_dist(rng);
  }
  std::cout << '\n';
  return 0;
}
