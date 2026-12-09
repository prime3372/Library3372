// Repository: Library3372
// File: benchmarks/math/enumerate_primes/solutions/segmented_sieve.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/enumerate_primes/solutions/segmented_sieve.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n;
  std::cin >> n;

  library3372::internal::Timer timer;
  std::vector<int> primes;
  if (n >= 2) {
    if (n >= 100) {
      primes.reserve((unsigned int)(1.2 * n / std::log((double)n)) + 16U);
    }
    primes.push_back(2);
    int limit = (int)std::sqrt((double)n);
    while ((long long)(limit + 1) * (limit + 1) <= n) ++limit;
    while ((long long)limit * limit > n) --limit;

    std::vector<unsigned char> small_p(limit + 1, 1);
    std::vector<int> base_primes;
    for (int i = 3; i <= limit; i += 2) {
      if (!small_p[i]) continue;
      base_primes.push_back(i);
      for (long long j = (long long)i * i; j <= limit; j += 2LL * i) {
        small_p[j] = 0;
      }
    }

    constexpr int block_size = 1 << 16;
    std::vector<unsigned char> block(block_size);
    for (long long low = 3; low <= n; low += block_size) {
      long long high = std::min((long long)n, low + block_size - 1);
      int len = (int)(high - low + 1);
      std::fill(block.begin(), block.begin() + len, 1);
      for (int p : base_primes) {
        long long start = ((low + p - 1) / p) * p;
        if (start < (long long)p * p) start = (long long)p * p;
        if ((start & 1LL) == 0LL) start += p;
        for (long long j = start; j <= high; j += 2LL * p) {
          block[j - low] = 0;
        }
      }
      for (int i = 0; i < len; i += 2) {
        if (block[i]) primes.push_back((int)(low + i));
      }
    }
  }
  double run_sec = timer.elapsed();

  unsigned long long ans_hash = 0;
  for (int p : primes) {
    ans_hash =
        library3372::internal::hash_combine(ans_hash, (unsigned long long)p);
  }

  std::cout << "hash " << ans_hash << '\n';
  std::cout << "time total " << run_sec << '\n';
  return 0;
}
