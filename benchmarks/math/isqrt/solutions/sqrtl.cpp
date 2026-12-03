// Repository: Library3372
// File: benchmarks/math/isqrt/solutions/sqrtl.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/isqrt/solutions/sqrtl.cpp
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

  int q;
  std::cin >> q;
  std::vector<long long> a(q);
  for (int i = 0; i < q; ++i) {
    std::cin >> a[i];
  }

  library3372::internal::Timer timer;
  std::vector<unsigned long long> res(q);
  for (int i = 0; i < q; ++i) {
    long long s = (long long)std::sqrt((long double)a[i]);
    while ((s + 1) * (s + 1) <= a[i]) ++s;
    while (s * s > a[i]) --s;
    res[i] = (unsigned long long)s;
  }
  double run_sec = timer.elapsed();

  unsigned long long ans_hash = 0;
  for (int i = 0; i < q; ++i) {
    ans_hash = library3372::internal::hash_combine(ans_hash, res[i]);
  }

  std::cout << "hash " << ans_hash << '\n';
  std::cout << "time run " << run_sec << '\n';
  return 0;
}
