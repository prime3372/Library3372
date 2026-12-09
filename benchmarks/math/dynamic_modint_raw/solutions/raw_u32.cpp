// Repository: Library3372
// File: benchmarks/math/dynamic_modint_raw/solutions/raw_u32.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/dynamic_modint_raw/solutions/raw_u32.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <iostream>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n, k;
  std::cin >> n >> k;
  std::vector<unsigned int> a(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> a[i];
  }

  constexpr unsigned int mod = 998244353U;
  library3372::internal::Timer timer;
  std::vector<unsigned int> c(n, 0U);
  for (int r = 0; r < k; ++r) {
    int s = r % n;
    for (int i = 0; i < n - s; ++i) {
      unsigned int v = c[i] + a[i + s];
      if (v >= mod) v -= mod;
      c[i] = v;
    }
    for (int i = n - s; i < n; ++i) {
      unsigned int v = c[i] + a[i + s - n];
      if (v >= mod) v -= mod;
      c[i] = v;
    }
  }
  double run_sec = timer.elapsed();

  unsigned long long ans_hash = 0;
  for (int i = 0; i < n; ++i) {
    ans_hash =
        library3372::internal::hash_combine(ans_hash, (unsigned long long)c[i]);
  }

  std::cout << "hash " << ans_hash << '\n';
  std::cout << "time total " << run_sec << '\n';
  return 0;
}
