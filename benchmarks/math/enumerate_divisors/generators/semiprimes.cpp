// Repository: Library3372
// File: benchmarks/math/enumerate_divisors/generators/semiprimes.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/enumerate_divisors/generators/semiprimes.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <cstdlib>
#include <iostream>
#include <random>

#include "library3372/internal/hash/hash_combine.hpp"
#include "library3372/math/is_prime.hpp"

namespace {

long long next_prime(long long x, long long min_p, long long max_p) {
  if (x <= 2) return 2;
  if ((x & 1LL) == 0) ++x;
  while (x <= max_p) {
    if (library3372::is_prime(x)) return x;
    x += 2;
  }
  x = min_p;
  if ((x & 1LL) == 0) ++x;
  while (x <= max_p) {
    if (library3372::is_prime(x)) return x;
    x += 2;
  }
  return min_p;
}

}  // namespace

int main(int, char* argv[]) {
  int q = std::atoi(argv[1]);
  long long min_p = std::atoll(argv[2]);
  long long max_p = std::atoll(argv[3]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0x6f81c3a50d92e417ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)q);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)min_p);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)max_p);
  std::mt19937_64 rng(seed);
  std::uniform_int_distribution<long long> dist(min_p, max_p);

  std::cout << q << '\n';
  for (int i = 0; i < q; ++i) {
    long long p = next_prime(dist(rng), min_p, max_p);
    long long r = next_prime(dist(rng), min_p, max_p);
    std::cout << p * r << (i + 1 == q ? '\n' : ' ');
  }
  return 0;
}
