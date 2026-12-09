// Repository: Library3372
// File: benchmarks/math/isqrt/solutions/newton.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/isqrt/solutions/newton.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <bit>
#include <iostream>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"
#include "library3372/internal/io/int128.hpp"

namespace {

long long isqrt_newton64(long long n) {
  if (n <= 1) return n;
  unsigned long long u = (unsigned long long)n;
  unsigned long long x = 1ULL << ((std::bit_width(u) + 1) >> 1);
  while (true) {
    unsigned long long nx = (x + u / x) >> 1;
    if (nx >= x) return (long long)x;
    x = nx;
  }
}

unsigned long long isqrt_newton128(unsigned __int128 u) {
  if (u <= 1) return (unsigned long long)u;
  unsigned long long hi = (unsigned long long)(u >> 64);
  int w = hi != 0ULL ? 64 + std::bit_width(hi)
                     : std::bit_width((unsigned long long)u);
  unsigned __int128 x = (unsigned __int128)1 << ((w + 1) >> 1);
  while (true) {
    unsigned __int128 nx = (x + u / x) >> 1;
    if (nx >= x) return (unsigned long long)x;
    x = nx;
  }
}

}  // namespace

int main() {
  using library3372::internal::operator>>;

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int q;
  std::cin >> q;
  std::vector<__int128> a128(q);
  bool fit_i64 = true;
  constexpr __int128 i64_max = (__int128)9223372036854775807LL;
  for (int i = 0; i < q; ++i) {
    std::cin >> a128[i];
    if (a128[i] > i64_max) fit_i64 = false;
  }

  unsigned long long ans_hash = 0;
  double run_sec = 0.0;
  if (fit_i64) {
    std::vector<long long> a(q);
    for (int i = 0; i < q; ++i) a[i] = (long long)a128[i];

    library3372::internal::Timer timer;
    std::vector<long long> res(q);
    for (int i = 0; i < q; ++i) {
      res[i] = isqrt_newton64(a[i]);
    }
    run_sec = timer.elapsed();

    for (int i = 0; i < q; ++i) {
      ans_hash = library3372::internal::hash_combine(
          ans_hash, (unsigned long long)res[i]);
    }
  } else {
    library3372::internal::Timer timer;
    std::vector<unsigned long long> res(q);
    for (int i = 0; i < q; ++i) {
      res[i] = isqrt_newton128((unsigned __int128)a128[i]);
    }
    run_sec = timer.elapsed();

    for (int i = 0; i < q; ++i) {
      ans_hash = library3372::internal::hash_combine(ans_hash, res[i]);
    }
  }

  std::cout << "hash " << ans_hash << '\n';
  std::cout << "time total " << run_sec << '\n';
  return 0;
}
