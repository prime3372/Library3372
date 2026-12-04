// Repository: Library3372
// File: benchmarks/string/rolling_hash/generators/random.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/string/rolling_hash/generators/random.cpp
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
  long long min_v = std::atoll(argv[3]);
  long long max_v = std::atoll(argv[4]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0x9e3779b97f4a7c15ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)q);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)min_v);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)max_v);
  std::mt19937_64 rng(seed);
  std::uniform_int_distribution<long long> val_dist(min_v, max_v);

  std::vector<long long> a(n);
  for (int i = 0; i < n; ++i) {
    a[i] = val_dist(rng);
  }
  // Plant repeated substrings so match and LCP queries hit non-trivial matches.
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
    int t = (int)(rng() & 1ULL);
    int len = 1 + (int)(rng() % (unsigned long long)std::max(1, n / 2));
    int l1 = (int)(rng() % (unsigned long long)(n - len + 1));
    int l2 = (int)(rng() % (unsigned long long)(n - len + 1));
    int r1 = l1 + len;
    int r2 = l2 + len;
    if (t == 0 && (rng() & 3ULL) == 0ULL && n >= 16) {
      int sub = 1 + (int)(rng() % (unsigned long long)std::min(n / 4, 256));
      int p1 = 0;
      int p2 = std::max(1, n / 8);
      if (p2 + sub <= n) {
        l1 = p1;
        r1 = p1 + sub;
        l2 = p2;
        r2 = p2 + sub;
      }
    }
    std::cout << t << ' ' << l1 << ' ' << r1 << ' ' << l2 << ' ' << r2 << "\n";
  }
  return 0;
}
