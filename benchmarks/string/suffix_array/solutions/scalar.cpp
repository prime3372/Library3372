// Repository: Library3372
// File: benchmarks/string/suffix_array/solutions/scalar.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/string/suffix_array/solutions/scalar.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#pragma GCC push_options
#pragma GCC target("no-avx2")
#undef __AVX2__

#include <iostream>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"
#include "library3372/string/suffix_array.hpp"

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int t;
  std::cin >> t;
  std::vector<std::vector<int>> as(t);
  for (int tc = 0; tc < t; ++tc) {
    int n;
    std::cin >> n;
    as[tc].resize(n);
    for (int i = 0; i < n; ++i) std::cin >> as[tc][i];
  }

  library3372::internal::Timer timer;
  std::vector<std::vector<int>> sas(t);
  for (int tc = 0; tc < t; ++tc) {
    sas[tc] = library3372::suffix_array(as[tc]);
  }
  double build_sec = timer.elapsed();

  unsigned long long ans_hash = 0ULL;
  for (const auto& sa : sas) {
    for (int x : sa) {
      ans_hash =
          library3372::internal::hash_combine(ans_hash, (unsigned long long)x);
    }
  }

  std::cout << "hash " << ans_hash << "\n";
  std::cout << "time total " << build_sec << "\n";
  return 0;
}

#pragma GCC pop_options
