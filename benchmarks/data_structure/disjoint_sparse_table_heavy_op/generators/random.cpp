// Repository: Library3372
// File: benchmarks/data_structure/disjoint_sparse_table_heavy_op/generators/random.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/data_structure/disjoint_sparse_table_heavy_op/generators/random.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <bit>
#include <cstdlib>
#include <iostream>
#include <random>
#include <utility>

#include "library3372/internal/hash/hash_combine.hpp"

int main(int argc, char* argv[]) {
  int n = std::atoi(argv[1]);
  int q = std::atoi(argv[2]);
  int k = std::atoi(argv[3]);
  int mode = argc >= 5 ? std::atoi(argv[4]) : 0;

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  constexpr int mod = 998244353;
  unsigned long long seed = 0x510e527fade682d1ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)q);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)k);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)mode);
  std::mt19937_64 rng(seed);
  std::uniform_int_distribution<int> val_dist(0, mod - 1);
  std::uniform_int_distribution<int> bound_dist(0, n);
  int max_level = std::max(0, (int)std::bit_width((unsigned int)n) - 1);
  std::uniform_int_distribution<int> level_dist(0, max_level);

  std::cout << n << ' ' << q << ' ' << k << '\n';
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < k; ++j) {
      if (j > 0) std::cout << ' ';
      std::cout << val_dist(rng) << ' ' << val_dist(rng);
    }
    std::cout << '\n';
  }
  for (int i = 0; i < q; ++i) {
    int l = 0;
    int r = 0;
    if (mode == 0) {
      l = bound_dist(rng);
      r = bound_dist(rng);
      if (l > r) std::swap(l, r);
    } else if (mode == 1) {
      int lv = level_dist(rng);
      int max_len = std::min(n, 1 << (lv + 1));
      int min_len = std::min(n, 1 << lv);
      int len = min_len + (int)(rng() % (unsigned int)(max_len - min_len + 1));
      l = (int)(rng() % (unsigned int)(n - len + 1));
      r = l + len;
    } else {
      int len = (int)(rng() % (unsigned int)std::min(16, n)) + 1;
      l = (int)(rng() % (unsigned int)(n - len + 1));
      r = l + len;
    }
    std::cout << l << ' ' << r << '\n';
  }
  return 0;
}
