// Repository: Library3372
// File: benchmarks/math/mod_mul/generators/random32.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/mod_mul/generators/random32.cpp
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
  int max_bits = argc >= 4 ? std::atoi(argv[3]) : 32;
  assert(q >= 1 && k >= 1 && (max_bits == 30 || max_bits == 32));

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  std::mt19937_64 rng(0x517cc1b727220a95ULL ^ ((unsigned long long)q << 32) ^
                      ((unsigned long long)k << 8) ^
                      (unsigned long long)max_bits);
  unsigned int max_m = max_bits == 30 ? ((1U << 30) - 1U) : 0xffffffffU;
  std::uniform_int_distribution<unsigned int> m_dist(3U, max_m);

  std::cout << q << '\n';
  for (int i = 0; i < q; ++i) {
    unsigned int m = m_dist(rng) | 1U;
    if (m > max_m) m -= 2U;
    std::uniform_int_distribution<unsigned int> xy_dist(1U, m - 1U);
    unsigned int x = xy_dist(rng);
    unsigned int y = xy_dist(rng);
    std::cout << m << ' ' << x << ' ' << y << ' ' << k << '\n';
  }
  return 0;
}
