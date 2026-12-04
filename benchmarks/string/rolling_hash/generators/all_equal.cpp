// Repository: Library3372
// File: benchmarks/string/rolling_hash/generators/all_equal.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/string/rolling_hash/generators/all_equal.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <random>

#include "library3372/internal/hash/hash_combine.hpp"

int main(int, char* argv[]) {
  int n = std::atoi(argv[1]);
  int q = std::atoi(argv[2]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0x243f6a8885a308d3ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)q);
  std::mt19937_64 rng(seed);

  std::cout << n << ' ' << q << "\n";
  for (int i = 0; i < n; ++i) {
    if (i > 0) std::cout << ' ';
    std::cout << 7;
  }
  std::cout << "\n";

  for (int i = 0; i < q; ++i) {
    int t = (int)(rng() & 1ULL);
    int len = std::max(1, n / 2) +
              (int)(rng() % (unsigned long long)std::max(1, n / 2));
    len = std::min(len, n);
    int l1 = (int)(rng() % (unsigned long long)(n - len + 1));
    int l2 = (int)(rng() % (unsigned long long)(n - len + 1));
    std::cout << t << ' ' << l1 << ' ' << (l1 + len) << ' ' << l2 << ' '
              << (l2 + len) << "\n";
  }
  return 0;
}
