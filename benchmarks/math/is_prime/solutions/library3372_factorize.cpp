// Repository: Library3372
// File: benchmarks/math/is_prime/solutions/library3372_factorize.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/is_prime/solutions/library3372_factorize.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <iostream>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"
#include "library3372/math/factorize.hpp"

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int q;
  std::cin >> q;
  std::vector<long long> a(q);
  long long max_a = 0;
  for (int i = 0; i < q; ++i) {
    std::cin >> a[i];
    if (a[i] > max_a) max_a = a[i];
  }
  if (max_a > (1LL << 40)) {
    std::cout << "skip max(A) > 2^40\n";
    return 0;
  }

  library3372::internal::Timer timer;
  std::vector<unsigned long long> res(q);
  for (int i = 0; i < q; ++i) {
    if (a[i] <= 1) {
      res[i] = 0ULL;
    } else {
      auto pf = library3372::factorize(a[i]);
      res[i] = (pf.size() == 1 && pf[0].second == 1) ? 1ULL : 0ULL;
    }
  }
  double run_sec = timer.elapsed();

  unsigned long long ans_hash = 0;
  for (int i = 0; i < q; ++i) {
    ans_hash = library3372::internal::hash_combine(ans_hash, res[i]);
  }

  std::cout << "hash " << ans_hash << '\n';
  std::cout << "time total " << run_sec << '\n';
  return 0;
}
