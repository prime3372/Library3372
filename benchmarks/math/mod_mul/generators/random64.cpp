// Repository: Library3372
// File: benchmarks/math/mod_mul/generators/random64.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/mod_mul/generators/random64.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <cassert>
#include <cstdlib>
#include <iostream>
#include <random>

int main(int argc, char* argv[]) {
  assert(argc >= 3);
  int q = std::atoi(argv[1]);
  int k = std::atoi(argv[2]);
  int max_bits = argc >= 4 ? std::atoi(argv[3]) : 63;
  assert(q >= 1 && k >= 1 && (max_bits == 62 || max_bits == 63));

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  std::mt19937_64 rng(0x8e9d7c6b5a493827ULL ^ ((unsigned long long)q << 32) ^
                      ((unsigned long long)k << 8) ^
                      (unsigned long long)max_bits);
  unsigned long long min_m =
      max_bits == 62 ? (1ULL << 61) + 1ULL : (1ULL << 62) + 1ULL;
  unsigned long long max_m = (1ULL << max_bits) - 1ULL;
  std::uniform_int_distribution<unsigned long long> m_dist(min_m, max_m);

  std::cout << q << '\n';
  for (int i = 0; i < q; ++i) {
    unsigned long long m = m_dist(rng) | 1ULL;
    if (m > max_m) m -= 2ULL;
    std::uniform_int_distribution<unsigned long long> xy_dist(1ULL, m - 1ULL);
    unsigned long long x = xy_dist(rng);
    unsigned long long y = xy_dist(rng);
    std::cout << m << ' ' << x << ' ' << y << ' ' << k << '\n';
  }
  return 0;
}
