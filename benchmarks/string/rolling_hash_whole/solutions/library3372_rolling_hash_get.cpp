// Repository: Library3372
// File: benchmarks/string/rolling_hash_whole/solutions/library3372_rolling_hash_get.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/string/rolling_hash_whole/solutions/library3372_rolling_hash_get.cpp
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

  int t, l;
  std::cin >> t >> l;
  std::vector<std::vector<long long>> a(t, std::vector<long long>(l));
  std::vector<std::vector<long long>> b(t, std::vector<long long>(l));
  for (int i = 0; i < t; ++i) {
    for (int j = 0; j < l; ++j) std::cin >> a[i][j];
    for (int j = 0; j < l; ++j) std::cin >> b[i][j];
  }

  library3372::internal::Timer timer;
  unsigned long long ans_hash = 0ULL;
  for (int i = 0; i < t; ++i) {
    library3372::RollingHash rha(a[i]);
    library3372::RollingHash rhb(b[i]);
    int eq = (int)(rha.get(0, l) == rhb.get(0, l));
    ans_hash =
        library3372::internal::hash_combine(ans_hash, (unsigned long long)eq);
  }
  double run_sec = timer.elapsed();

  std::cout << "hash " << ans_hash << '\n';
  std::cout << "time total " << run_sec << '\n';
  return 0;
}
