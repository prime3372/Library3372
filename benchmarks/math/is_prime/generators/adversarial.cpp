// Repository: Library3372
// File: benchmarks/math/is_prime/generators/adversarial.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/is_prime/generators/adversarial.cpp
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

  unsigned long long seed = 0x6a09e667f3bcc908ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)q);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)mode);
  std::mt19937_64 rng(seed);

  std::vector<long long> pool;
  if (mode == 0) {
    // Edge cases, 32-bit/64-bit threshold, strong pseudoprimes, and Carmichael
    // numbers (6k+1)(12k+1)(18k+1).
    pool = {0LL,
            1LL,
            2LL,
            3LL,
            4LL,
            341550071728321LL,
            3825123056546413051LL,
            3215031751LL,
            4759123141LL,
            1122004669633LL,
            2152302898747LL,
            3474749660383LL};
    for (long long k = 1; (int)pool.size() < 2048 && k < 500000; ++k) {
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
  } else {
    // High v2(n - 1) primes and composites k * 2^48 + 1.
    for (long long k = 1; (int)pool.size() < 2048; ++k) {
      long long x = (k << 48) + 1LL;
      if (x <= 0) break;
      pool.push_back(x);
    }
  }

  std::uniform_int_distribution<int> idx_dist(0, (int)pool.size() - 1);
  std::cout << q << '\n';
  for (int i = 0; i < q; ++i) {
    std::cout << pool[idx_dist(rng)] << (i + 1 == q ? '\n' : ' ');
  }
  return 0;
}
