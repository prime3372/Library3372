// Repository: Library3372
// File: benchmarks/string/rolling_hash/generators/near_match.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/string/rolling_hash/generators/near_match.cpp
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

  std::vector<int> a(n, 0);
  // Place mismatches near the middle and end so LCP binary search runs full
  // log(L) iterations without early exit.
  int mid = n / 2;
  a[mid] = 1;
  a[n - 1] = 2;

  std::cout << n << ' ' << q << "\n";
  for (int i = 0; i < n; ++i) {
    if (i > 0) std::cout << ' ';
    std::cout << a[i];
  }
  std::cout << "\n";

  for (int i = 0; i < q; ++i) {
    int t = (i % 4 == 0) ? 0 : 1;
    int l1 = (int)(rng() % (unsigned long long)std::max(1, n / 4));
    int r1 =
        mid + 1 + (int)(rng() % (unsigned long long)std::max(1, n - mid - 1));
    int l2 = (int)(rng() % (unsigned long long)std::max(1, n / 4));
    if (l1 == l2) l2 = (l2 + 1) % std::max(1, n / 4);
    int r2 = n;
    std::cout << t << ' ' << l1 << ' ' << r1 << ' ' << l2 << ' ' << r2 << "\n";
  }
  return 0;
}
