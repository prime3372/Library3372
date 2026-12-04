// Repository: Library3372
// File: benchmarks/math/floor_sum/generators/edge_and_norm.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/floor_sum/generators/edge_and_norm.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <climits>
#include <cstdlib>
#include <iostream>
#include <random>

#include "library3372/internal/hash/hash_combine.hpp"

int main(int, char* argv[]) {
  int q = std::atoi(argv[1]);
  int mode = std::atoi(argv[2]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0x510e527fade682d1ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)q);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)mode);
  std::mt19937_64 rng(seed);
  std::cout << q << '\n';
  if (mode == 0) {
    // Normalized 0 <= a, b < m in 64-bit range.
    std::uniform_int_distribution<long long> m_dist(1, LLONG_MAX);
    std::uniform_int_distribution<long long> n_dist(0, LLONG_MAX);
    for (int i = 0; i < q; ++i) {
      long long m = m_dist(rng);
      long long n = n_dist(rng);
      std::uniform_int_distribution<long long> ab_dist(0, m - 1);
      std::cout << n << ' ' << m << ' ' << ab_dist(rng) << ' ' << ab_dist(rng)
                << '\n';
    }
  } else {
    // Edge cases: n = 0, m = 1, LLONG_MIN, negative a/b.
    std::uniform_int_distribution<long long> full_dist(LLONG_MIN, LLONG_MAX);
    std::uniform_int_distribution<long long> m_dist(1, LLONG_MAX);
    for (int i = 0; i < q; ++i) {
      int r = i & 7;
      if (r == 0) {
        std::cout << "0 " << m_dist(rng) << ' ' << full_dist(rng) << ' '
                  << full_dist(rng) << '\n';
      } else if (r == 1) {
        std::cout << m_dist(rng) << " 1 " << full_dist(rng) << ' '
                  << full_dist(rng) << '\n';
      } else if (r == 2) {
        std::cout << m_dist(rng) << ' ' << m_dist(rng) << ' ' << LLONG_MIN
                  << ' ' << LLONG_MIN << '\n';
      } else {
        std::cout << m_dist(rng) << ' ' << m_dist(rng) << ' ' << full_dist(rng)
                  << ' ' << full_dist(rng) << '\n';
      }
    }
  }
  return 0;
}
