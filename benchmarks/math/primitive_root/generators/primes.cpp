// Repository: Library3372
// File: benchmarks/math/primitive_root/generators/primes.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/primitive_root/generators/primes.cpp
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
  long long min_val = std::atoll(argv[2]);
  long long max_val = std::atoll(argv[3]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0x13579bdf02468aceULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)q);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)min_val);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)max_val);
  std::mt19937_64 rng(seed);
  std::uniform_int_distribution<long long> dist(min_val, max_val);

  constexpr int pool_size = 4096;
  std::vector<long long> pool;
  pool.reserve(pool_size);
  unsigned long long umax = (unsigned long long)max_val;
  while ((int)pool.size() < pool_size) {
    unsigned long long x = (unsigned long long)dist(rng);
    if (x > 2ULL) x |= 1ULL;
    while (x <= umax && !library3372::is_prime((long long)x)) {
      unsigned long long step = (x == 2ULL ? 1ULL : 2ULL);
      if (x > umax - step) {
        x = umax + 1ULL;
        break;
      }
      x += step;
    }
    if (x <= umax) pool.push_back((long long)x);
  }

  std::uniform_int_distribution<int> idx_dist(0, pool_size - 1);
  std::cout << q << '\n';
  for (int i = 0; i < q; ++i) {
    std::cout << pool[idx_dist(rng)] << (i + 1 == q ? '\n' : ' ');
  }
  return 0;
}
