// Repository: Library3372
// File: benchmarks/math/enumerate_primes/solutions/eratosthenes.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/enumerate_primes/solutions/eratosthenes.cpp
// Author: prime3372
// License: CC0 1.0 Universal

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
  if (n > 500000000) {
    std::cout << "skip N > 5 * 10^8\n";
    return 0;
  }

  library3372::internal::Timer timer;
  std::vector<unsigned char> is_p((unsigned int)n + 1U, 1);
  if (n >= 0) is_p[0] = 0;
  if (n >= 1) is_p[1] = 0;
  for (long long i = 2; i * i <= n; ++i) {
    if (!is_p[i]) continue;
    for (long long j = i * i; j <= n; j += i) {
      is_p[j] = 0;
    }
  }
  std::vector<int> primes;
  if (n >= 100) {
    primes.reserve((unsigned int)(1.2 * n / std::log((double)n)) + 16U);
  }
  for (long long i = 2; i <= n; ++i) {
    if (is_p[i]) primes.push_back((int)i);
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
