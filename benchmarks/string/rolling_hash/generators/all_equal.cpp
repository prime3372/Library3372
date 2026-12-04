// Repository: Library3372
// File: benchmarks/string/rolling_hash/generators/all_equal.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/string/rolling_hash/generators/all_equal.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <cassert>
#include <cstdlib>
#include <iostream>
#include <random>

int main(int argc, char* argv[]) {
  assert(argc >= 3);
  int n = std::atoi(argv[1]);
  int q = std::atoi(argv[2]);
  assert(n >= 1 && q >= 1);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  std::mt19937_64 rng(0x243f6a8885a308d3ULL ^ ((unsigned long long)n << 32) ^
                      (unsigned long long)q);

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
