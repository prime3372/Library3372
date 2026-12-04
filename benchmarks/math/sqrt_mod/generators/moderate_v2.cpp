// Repository: Library3372
// File: benchmarks/math/sqrt_mod/generators/moderate_v2.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/sqrt_mod/generators/moderate_v2.cpp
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

  unsigned long long seed = 0x9b05688c2b3e6c1fULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)q);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)mode);
  std::mt19937_64 rng(seed);

  constexpr int pool_size = 512;
  std::vector<long long> pool;
  pool.reserve(pool_size);

  if (mode == 0) {
    // Moderate v2(p - 1) in [12, 22] right below Cipolla cutoff (i*i < 8*63).
    std::uniform_int_distribution<int> s_dist(12, 22);
    while ((int)pool.size() < pool_size) {
      int s = s_dist(rng);
      long long max_k = ((1ULL << 62) - 1ULL) >> s;
      long long min_k = std::max(1LL, max_k >> 1);
      std::uniform_int_distribution<long long> k_dist(min_k, max_k);
      long long k = k_dist(rng) | 1LL;
      long long p = (k << s) + 1LL;
      if (library3372::is_prime(p)) pool.push_back(p);
    }
  } else {
    // High v2(p - 1) in [48, 56] with mixed QRs and non-QRs.
    std::uniform_int_distribution<int> s_dist(48, 56);
    while ((int)pool.size() < pool_size) {
      int s = s_dist(rng);
      long long max_k = ((1ULL << 62) - 1ULL) >> s;
      long long min_k = std::max(1LL, max_k >> 1);
      std::uniform_int_distribution<long long> k_dist(min_k, max_k);
      long long k = k_dist(rng) | 1LL;
      long long p = (k << s) + 1LL;
      if (library3372::is_prime(p)) pool.push_back(p);
    }
  }

  std::uniform_int_distribution<int> idx_dist(0, pool_size - 1);
  std::cout << q << '\n';
  for (int i = 0; i < q; ++i) {
    long long p = pool[idx_dist(rng)];
    std::uniform_int_distribution<long long> a_dist(0, p - 1);
    long long a = a_dist(rng);
    if (mode == 0 || (i & 1) == 0) {
      unsigned __int128 sq = (unsigned __int128)a * (unsigned __int128)a;
      a = (long long)(sq % (unsigned long long)p);
    }
    std::cout << a << ' ' << p << '\n';
  }
  return 0;
}
