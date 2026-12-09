// Repository: Library3372
// File: benchmarks/string/rolling_hash/generators/same_only.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/string/rolling_hash/generators/same_only.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <random>
#include <vector>

#include "library3372/internal/hash/hash_combine.hpp"

int main(int, char* argv[]) {
  int n = std::atoi(argv[1]);
  int q = std::atoi(argv[2]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0x517cc1b727220a95ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)q);
  std::mt19937_64 rng(seed);
  std::uniform_int_distribution<long long> val_dist(0, 25);

  std::vector<long long> a(n);
  for (int i = 0; i < n; ++i) {
    a[i] = val_dist(rng);
  }
  if (n >= 16) {
    int block = std::min(n / 4, 256);
    for (int p = 0; p + block <= n; p += std::max(1, n / 8)) {
      if (p > 0) {
        for (int k = 0; k < block; ++k) {
          a[p + k] = a[k];
        }
      }
    }
  }

  std::cout << n << ' ' << q << "\n";
  for (int i = 0; i < n; ++i) {
    if (i > 0) std::cout << ' ';
    std::cout << a[i];
  }
  std::cout << "\n";

  for (int i = 0; i < q; ++i) {
    int len = 1 + (int)(rng() % (unsigned long long)std::max(1, n / 2));
    int l1 = (int)(rng() % (unsigned long long)(n - len + 1));
    int l2 = (int)(rng() % (unsigned long long)(n - len + 1));
    int r1 = l1 + len;
    int r2 = l2 + len;
    if ((rng() & 1ULL) == 0ULL && n >= 16) {
      int sub = 1 + (int)(rng() % (unsigned long long)std::min(n / 4, 256));
      int p2 = std::max(1, n / 8);
      if (p2 + sub <= n) {
        l1 = 0;
        r1 = sub;
        l2 = p2;
        r2 = p2 + sub;
      }
    }
    std::cout << "0 " << l1 << ' ' << r1 << ' ' << l2 << ' ' << r2 << "\n";
  }
  return 0;
}
