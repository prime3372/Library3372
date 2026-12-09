// Repository: Library3372
// File: benchmarks/string/z_algorithm/solutions/library3372_rolling_hash.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/string/z_algorithm/solutions/library3372_rolling_hash.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <iostream>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"
#include "library3372/string/rolling_hash.hpp"

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n;
  std::cin >> n;
  std::vector<int> a(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> a[i];
  }

  library3372::internal::Timer timer;
  library3372::RollingHash rh(a);
  std::vector<int> z(n);
  for (int i = 0; i < n; ++i) {
    z[i] = rh.lcp(0, n, i, n);
  }
  double build_sec = timer.elapsed();

  unsigned long long ans_hash = 0ULL;
  for (int x : z) {
    ans_hash =
        library3372::internal::hash_combine(ans_hash, (unsigned long long)x);
  }

  std::cout << "hash " << ans_hash << "\n";
  std::cout << "time total " << build_sec << "\n";
  return 0;
}
