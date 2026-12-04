// Repository: Library3372
// File: benchmarks/math/floor_sum/generators/random.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/floor_sum/generators/random.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <cstdlib>
#include <iostream>
#include <random>

#include "library3372/internal/hash/hash_combine.hpp"

int main(int, char* argv[]) {
  int q = std::atoi(argv[1]);
  long long max_n = std::atoll(argv[2]);
  long long max_m = std::atoll(argv[3]);
  long long min_ab = std::atoll(argv[4]);
  long long max_ab = std::atoll(argv[5]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0x517cc1b727220a95ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)q);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)max_n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)max_m);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)min_ab);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)max_ab);
  std::mt19937_64 rng(seed);
  std::uniform_int_distribution<long long> dist_n(0, max_n);
  std::uniform_int_distribution<long long> dist_m(1, max_m);
  std::uniform_int_distribution<long long> dist_ab(min_ab, max_ab);

  std::cout << q << '\n';
  for (int i = 0; i < q; ++i) {
    std::cout << dist_n(rng) << ' ' << dist_m(rng) << ' ' << dist_ab(rng) << ' '
              << dist_ab(rng) << '\n';
  }
  return 0;
}
