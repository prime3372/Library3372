// Repository: Library3372
// File: benchmarks/math/factorize/generators/adversarial.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/factorize/generators/adversarial.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <cstdlib>
#include <iostream>
#include <random>
#include <vector>

#include "library3372/internal/hash/hash_combine.hpp"
#include "library3372/math/is_prime.hpp"

int main(int, char* argv[]) {
  int q = std::atoi(argv[1]);
  int mode = std::atoi(argv[2]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0xf0e1d2c3b4a59687ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)q);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)mode);
  std::mt19937_64 rng(seed);

  std::vector<long long> pool;
  if (mode == 0) {
    // Smooth / many-factor numbers >= 2^15, 3 * large_prime, small edge cases.
    constexpr long long small_p[] = {2,  3,  5,  7,  11, 13,
                                     17, 19, 23, 29, 31, 37};
    pool.push_back(1);
    pool.push_back(2);
    pool.push_back(1ULL << 62);
    pool.push_back((1ULL << 62) - 1);
    std::uniform_int_distribution<long long> p_dist(100000000LL, 1000000000LL);
    std::vector<long long> big_p;
    for (int i = 0; i < 64; ++i) {
      long long p = p_dist(rng) | 1LL;
      while (!library3372::is_prime(p)) p += 2;
      big_p.push_back(p);
    }
    for (int i = 0; i < 2048; ++i) {
      long long r = (long long)(rng() % 3ULL);
      if (r == 0) {
        long long x = 1;
        for (int j = 0; j < 12; ++j) {
          long long p = small_p[rng() % 12ULL];
          if (x <= (1LL << 62) / p) x *= p;
        }
        if (x < (1LL << 15)) x *= 32771;
        pool.push_back(x);
      } else if (r == 1) {
        long long p = big_p[rng() % big_p.size()];
        long long m = small_p[rng() % 8ULL];
        pool.push_back(p * m);
      } else {
        long long p = big_p[rng() % big_p.size()];
        pool.push_back(p * p);
      }
    }
  } else {
    // Carmichael numbers (6k+1)(12k+1)(18k+1) + prime cubes.
    for (long long k = 1; (int)pool.size() < 512 && k < 500000; ++k) {
      long long a = 6 * k + 1;
      long long b = 12 * k + 1;
      long long c = 18 * k + 1;
      if (library3372::is_prime(a) && library3372::is_prime(b) &&
          library3372::is_prime(c)) {
        unsigned __int128 prod = (unsigned __int128)a * b * c;
        if (prod <= (unsigned __int128)9223372036854775807LL) {
          pool.push_back((long long)prod);
        }
      }
    }
    for (long long p = 1000003; (int)pool.size() < 768; p += 2) {
      if (library3372::is_prime(p)) pool.push_back(p * p * p);
    }
  }

  std::uniform_int_distribution<int> idx_dist(0, (int)pool.size() - 1);
  std::cout << q << '\n';
  for (int i = 0; i < q; ++i) {
    std::cout << pool[idx_dist(rng)] << (i + 1 == q ? '\n' : ' ');
  }
  return 0;
}
