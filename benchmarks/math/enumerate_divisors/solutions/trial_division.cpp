// Repository: Library3372
// File: benchmarks/math/enumerate_divisors/solutions/trial_division.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/enumerate_divisors/solutions/trial_division.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <iostream>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"

namespace {

std::vector<long long> enumerate_divisors_trial(long long n) {
  std::vector<long long> small;
  std::vector<long long> large;
  for (long long d = 1; d <= n / d; ++d) {
    if (n % d == 0) {
      small.push_back(d);
      if (d != n / d) large.push_back(n / d);
    }
  }
  small.reserve(small.size() + large.size());
  for (int i = (int)large.size() - 1; i >= 0; --i) {
    small.push_back(large[(unsigned int)i]);
  }
  return small;
}

}  // namespace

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

  if (max_a > 10000000000LL) {
    std::cout << "skip max A_i > 10^10\n";
    return 0;
  }

  library3372::internal::Timer timer;
  std::vector<std::vector<long long>> res(q);
  for (int i = 0; i < q; ++i) {
    res[i] = enumerate_divisors_trial(a[i]);
  }
  double run_sec = timer.elapsed();

  unsigned long long ans_hash = 0;
  for (int i = 0; i < q; ++i) {
    ans_hash = library3372::internal::hash_combine(
        ans_hash, (unsigned long long)res[i].size());
    for (long long d : res[i]) {
      ans_hash =
          library3372::internal::hash_combine(ans_hash, (unsigned long long)d);
    }
  }

  std::cout << "hash " << ans_hash << '\n';
  std::cout << "time total " << run_sec << '\n';
  return 0;
}
