// Repository: Library3372
// File: benchmarks/math/enumerate_divisors/generators/smooth.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/enumerate_divisors/generators/smooth.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <cstdlib>
#include <iostream>
#include <random>

#include "library3372/internal/hash/hash_combine.hpp"

int main(int, char* argv[]) {
  int q = std::atoi(argv[1]);
  long long max_val = std::atoll(argv[2]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0x5c3a91e7b2408d1fULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)q);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)max_val);
  std::mt19937_64 rng(seed);

  static constexpr long long primes[] = {2,  3,  5,  7,  11, 13,
                                         17, 19, 23, 29, 31, 37};
  std::uniform_int_distribution<int> p_dist(0, 11);

  std::cout << q << '\n';
  for (int i = 0; i < q; ++i) {
    long long x = 1;
    while (true) {
      long long p = primes[p_dist(rng)];
      if (x > max_val / p) break;
      x *= p;
    }
    std::cout << x << (i + 1 == q ? '\n' : ' ');
  }
  return 0;
}
