// Repository: Library3372
// File: benchmarks/math/is_prime/solutions/miller_rabin_12bases.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/is_prime/solutions/miller_rabin_12bases.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <bit>
#include <iostream>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"
#include "library3372/internal/math/montgomery.hpp"

namespace {

bool is_prime_12bases(long long n) {
  if (n <= 1) return false;
  if (n <= 3) return true;
  unsigned long long u = (unsigned long long)n;
  if ((u & 1ULL) == 0ULL) return false;
  unsigned long long d = u - 1;
  int s = std::countr_zero(d);
  d >>= s;

  const library3372::internal::Montgomery64 mont(u);
  const unsigned long long one = mont.one();
  const unsigned long long neg_one = u - one;
  constexpr unsigned long long bases[] = {2,  3,  5,  7,  11, 13,
                                          17, 19, 23, 29, 31, 37};
  for (unsigned long long b : bases) {
    if (b >= u) break;
    unsigned long long x = mont.pow(mont.to_mont(b), d);
    if (x == one || x == neg_one) continue;
    for (int r = 1; r < s; ++r) {
      x = mont.mul(x, x);
      if (x == neg_one) break;
    }
    if (x != neg_one) return false;
  }
  return true;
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
  std::vector<unsigned long long> res(q);
  for (int i = 0; i < q; ++i) {
    res[i] = is_prime_12bases(a[i]) ? 1ULL : 0ULL;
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
