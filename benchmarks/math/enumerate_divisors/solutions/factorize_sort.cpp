// Repository: Library3372
// File: benchmarks/math/enumerate_divisors/solutions/factorize_sort.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/enumerate_divisors/solutions/factorize_sort.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <iostream>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"
#include "library3372/math/factorize.hpp"

namespace {

std::vector<long long> enumerate_divisors_sort(long long n) {
  auto factors = library3372::factorize(n);
  int num_divisors = 1;
  for (const auto& [p, e] : factors) {
    num_divisors *= e + 1;
  }
  std::vector<long long> res;
  res.reserve((unsigned int)num_divisors);
  res.push_back(1);
  for (const auto& [p, e] : factors) {
    int cur_size = (int)res.size();
    for (int i = 0; i < cur_size * e; ++i) {
      res.push_back(res[(unsigned int)i] * p);
    }
  }
  std::sort(res.begin(), res.end());
  return res;
}

}  // namespace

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
  std::vector<std::vector<long long>> res(q);
  for (int i = 0; i < q; ++i) {
    res[i] = enumerate_divisors_sort(a[i]);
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
