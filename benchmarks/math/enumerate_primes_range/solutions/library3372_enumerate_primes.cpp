// Repository: Library3372
// File: benchmarks/math/enumerate_primes_range/solutions/library3372_enumerate_primes.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/enumerate_primes_range/solutions/library3372_enumerate_primes.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <iostream>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"
#include "library3372/math/enumerate_primes.hpp"

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  long long l, r;
  std::cin >> l >> r;
  if (r > 500000001LL) {
    std::cout << "skip R > 5e8 + 1\n";
    return 0;
  }

  library3372::internal::Timer timer;
  std::vector<int> primes;
  if (l < r && r > 0) {
    std::vector<int> all_primes = library3372::enumerate_primes((int)(r - 1));
    auto it = std::lower_bound(all_primes.begin(), all_primes.end(), (int)l);
    primes.assign(it, all_primes.end());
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
