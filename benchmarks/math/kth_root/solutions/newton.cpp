// Repository: Library3372
// File: benchmarks/math/kth_root/solutions/newton.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/kth_root/solutions/newton.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <bit>
#include <iostream>
#include <utility>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"

namespace {

bool pow_le(unsigned long long base, unsigned long long k,
            unsigned long long limit) {
  unsigned __int128 p = 1;
  unsigned __int128 b = base;
  while (k > 0) {
    if ((k & 1ULL) != 0ULL) {
      if (p > limit / b) return false;
      p *= b;
    }
    k >>= 1;
    if (k > 0) {
      if (b > limit / b) return false;
      b *= b;
    }
  }
  return true;
}

unsigned long long pow_u128_clamped(unsigned long long base,
                                    unsigned long long k,
                                    unsigned long long limit) {
  unsigned __int128 p = 1;
  unsigned __int128 b = base;
  while (k > 0) {
    if ((k & 1ULL) != 0ULL) {
      if (p > limit / b) return limit + 1;
      p *= b;
    }
    k >>= 1;
    if (k > 0) {
      if (b > limit / b) return limit + 1;
      b *= b;
    }
  }
  return (unsigned long long)p;
}

long long kth_root_newton(long long a, long long k) {
  if (a <= 1 || k == 1) return a;
  unsigned long long u = (unsigned long long)a;
  unsigned long long uk = (unsigned long long)k;
  int w = std::bit_width(u);
  if (uk >= (unsigned long long)w) return 1;

  unsigned long long x = 1ULL << ((w - 1) / (int)uk + 1);
  while (true) {
    unsigned long long xp = pow_u128_clamped(x, uk - 1, u);
    unsigned long long q = u / xp;
    unsigned long long nx = ((uk - 1) * x + q) / uk;
    if (nx >= x) break;
    x = nx;
  }
  while (!pow_le(x, uk, u)) --x;
  return (long long)x;
}

}  // namespace

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int q;
  std::cin >> q;
  std::vector<std::pair<long long, long long>> qs(q);
  for (int i = 0; i < q; ++i) {
    std::cin >> qs[i].first >> qs[i].second;
  }

  library3372::internal::Timer timer;
  std::vector<unsigned long long> res(q);
  for (int i = 0; i < q; ++i) {
    res[i] = (unsigned long long)kth_root_newton(qs[i].first, qs[i].second);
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
