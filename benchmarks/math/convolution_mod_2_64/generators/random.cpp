// Repository: Library3372
// File: benchmarks/math/convolution_mod_2_64/generators/random.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/convolution_mod_2_64/generators/random.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <cstdlib>
#include <iostream>
#include <random>

#include "library3372/internal/hash/hash_combine.hpp"

int main(int, char* argv[]) {
  int t = std::atoi(argv[1]);
  int n = std::atoi(argv[2]);
  int m = std::atoi(argv[3]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0x91e10da5c79e7b1dULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)t);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)m);
  std::mt19937_64 rng(seed);

  std::cout << t << '\n';
  for (int tc = 0; tc < t; ++tc) {
    std::cout << n << ' ' << m << '\n';
    for (int i = 0; i < n; ++i) {
      if (i > 0) std::cout << ' ';
      std::cout << rng();
    }
    std::cout << '\n';
    for (int i = 0; i < m; ++i) {
      if (i > 0) std::cout << ' ';
      std::cout << rng();
    }
    std::cout << '\n';
  }
  return 0;
}
