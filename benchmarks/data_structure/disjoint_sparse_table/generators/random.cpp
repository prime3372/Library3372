// Repository: Library3372
// File: benchmarks/data_structure/disjoint_sparse_table/generators/random.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/data_structure/disjoint_sparse_table/generators/random.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdlib>
#include <iostream>
#include <random>
#include <utility>

int main(int argc, char* argv[]) {
  assert(argc >= 3);
  int n = std::atoi(argv[1]);
  int q = std::atoi(argv[2]);
  int mode = argc >= 4 ? std::atoi(argv[3]) : 0;
  assert(n >= 1 && q >= 1 && mode >= 0 && mode <= 3);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  constexpr int mod = 998244353;
  std::mt19937_64 rng(0xbb67ae8584caa73bULL ^ ((unsigned long long)n << 32) ^
                      ((unsigned long long)q << 8) ^ (unsigned long long)mode);
  std::uniform_int_distribution<int> val_dist(0, mod - 1);
  std::uniform_int_distribution<int> bound_dist(0, n);
  int max_k = std::max(0, (int)std::bit_width((unsigned int)n) - 1);
  std::uniform_int_distribution<int> level_dist(0, max_k);

  std::cout << n << ' ' << q << '\n';
  for (int i = 0; i < n; ++i) {
    std::cout << val_dist(rng) << ' ' << val_dist(rng) << '\n';
  }
  for (int i = 0; i < q; ++i) {
    int l = 0;
    int r = 0;
    if (mode == 0) {
      l = bound_dist(rng);
      r = bound_dist(rng);
      if (l > r) std::swap(l, r);
    } else if (mode == 1) {
      int k = level_dist(rng);
      int max_len = std::min(n, 1 << (k + 1));
      int min_len = std::min(n, 1 << k);
      int len = min_len + (int)(rng() % (unsigned int)(max_len - min_len + 1));
      l = (int)(rng() % (unsigned int)(n - len + 1));
      r = l + len;
    } else if (mode == 2) {
      int len = (int)(rng() % (unsigned int)std::min(16, n)) + 1;
      l = (int)(rng() % (unsigned int)(n - len + 1));
      r = l + len;
    } else {
      if ((rng() & 3ULL) == 0ULL) {
        l = bound_dist(rng);
        r = l;
      } else {
        l = (int)(rng() % (unsigned int)n);
        r = l + 1;
      }
    }
    std::cout << l << ' ' << r << '\n';
  }
  return 0;
}
