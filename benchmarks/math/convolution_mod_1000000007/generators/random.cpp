// Repository: Library3372
// File: benchmarks/math/convolution_mod_1000000007/generators/random.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/convolution_mod_1000000007/generators/random.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <cstdlib>
#include <iostream>
#include <random>

#include "library3372/internal/hash/hash_combine.hpp"

int main(int argc, char* argv[]) {
  int t = std::atoi(argv[1]);
  int n = std::atoi(argv[2]);
  int m = std::atoi(argv[3]);
  int mode = argc >= 5 ? std::atoi(argv[4]) : 0;

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0x517cc1b727220a95ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)t);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)m);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)mode);
  std::mt19937_64 rng(seed);
  std::uniform_int_distribution<int> dist(0, 1000000006);

  std::cout << t << '\n';
  for (int tc = 0; tc < t; ++tc) {
    std::cout << n << ' ' << m << '\n';
    for (int i = 0; i < n; ++i) {
      if (i > 0) std::cout << ' ';
      std::cout << (mode == 1 ? 1000000006 : dist(rng));
    }
    std::cout << '\n';
    for (int i = 0; i < m; ++i) {
      if (i > 0) std::cout << ' ';
      std::cout << (mode == 1 ? 1000000006 : dist(rng));
    }
    std::cout << '\n';
  }
  return 0;
}
