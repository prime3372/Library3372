// Repository: Library3372
// File: benchmarks/string/rolling_hash_whole/generators/random.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/string/rolling_hash_whole/generators/random.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <cstdlib>
#include <iostream>
#include <random>
#include <vector>

#include "library3372/internal/hash/hash_combine.hpp"

int main(int, char* argv[]) {
  int t = std::atoi(argv[1]);
  int l = std::atoi(argv[2]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0x3c6ef372fe94f82bULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)t);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)l);
  std::mt19937_64 rng(seed);
  std::uniform_int_distribution<long long> val_dist(-1000000000000000000LL,
                                                    1000000000000000000LL);

  std::cout << t << ' ' << l << '\n';
  std::vector<long long> a(l);
  for (int tc = 0; tc < t; ++tc) {
    for (int i = 0; i < l; ++i) a[i] = val_dist(rng);
    for (int i = 0; i < l; ++i) {
      if (i > 0) std::cout << ' ';
      std::cout << a[i];
    }
    std::cout << '\n';
    if ((rng() & 1ULL) == 1ULL) {
      int pos = (int)(rng() % (unsigned long long)l);
      a[pos] =
          (a[pos] == 1000000000000000000LL) ? (a[pos] - 1LL) : (a[pos] + 1LL);
    }
    for (int i = 0; i < l; ++i) {
      if (i > 0) std::cout << ' ';
      std::cout << a[i];
    }
    std::cout << '\n';
  }
  return 0;
}
