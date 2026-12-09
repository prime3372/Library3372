// Repository: Library3372
// File: benchmarks/math/enumerate_primes_range/solutions/library3372_is_prime.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/enumerate_primes_range/solutions/library3372_is_prime.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <iostream>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"
#include "library3372/math/is_prime.hpp"

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  long long l, r;
  std::cin >> l >> r;
  if (r - l > 10000000LL) {
    std::cout << "skip R - L > 10^7\n";
    return 0;
  }

  library3372::internal::Timer timer;
  std::vector<long long> primes;
  for (long long x = l; x < r; ++x) {
    if (library3372::is_prime(x)) primes.push_back(x);
  }
  double run_sec = timer.elapsed();

  unsigned long long ans_hash = 0;
  for (long long p : primes) {
    ans_hash =
        library3372::internal::hash_combine(ans_hash, (unsigned long long)p);
  }

  std::cout << "hash " << ans_hash << '\n';
  std::cout << "time total " << run_sec << '\n';
  return 0;
}
