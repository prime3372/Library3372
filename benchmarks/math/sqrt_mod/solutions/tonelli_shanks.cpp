// Repository: Library3372
// File: benchmarks/math/sqrt_mod/solutions/tonelli_shanks.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/sqrt_mod/solutions/tonelli_shanks.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <bit>
#include <iostream>
#include <optional>
#include <utility>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"
#include "library3372/internal/math/montgomery.hpp"

namespace {

using U64 = unsigned long long;

int jacobi_bin(U64 a, U64 n) {
  int neg = 0;
  while (a != 0) {
    int s = std::countr_zero(a);
    a >>= s;
    neg ^= (s & 1) & (int)((n ^ (n >> 1)) >> 1);
    if (a < n) {
      neg ^= (int)((a & n) >> 1) & 1;
      U64 tmp = a;
      a = n - a;
      n = tmp;
    } else {
      a -= n;
    }
  }
  return n == 1 ? (neg != 0 ? -1 : 1) : 0;
}

std::optional<long long> sqrt_mod_tonelli(long long a, long long p) {
  long long rem = a % p;
  if (rem < 0) rem += p;
  if (rem <= 1) return rem;

  U64 u = (U64)p;
  library3372::internal::Montgomery64 mont(u);
  U64 one = mont.one();
  U64 am = mont.to_mont((U64)rem);

  int s = std::countr_zero(u - 1ULL);
  if (s == 1) {
    U64 xm = mont.pow(am, (u + 1ULL) >> 2);
    if (mont.mul(xm, xm) != am) return std::nullopt;
    long long res = (long long)mont.from_mont(xm);
    return res <= p - res ? res : p - res;
  }

  U64 q = (u - 1ULL) >> s;
  U64 r = mont.pow(am, (q - 1ULL) >> 1);
  U64 x = mont.mul(am, r);
  U64 t = mont.mul(x, r);

  if (t != one) {
    int i = 0;
    U64 tt = t;
    while (tt != one) {
      tt = mont.mul(tt, tt);
      ++i;
    }
    if (i == s) return std::nullopt;

    U64 z = 2;
    while (jacobi_bin(z, u) != -1) ++z;
    U64 c = mont.pow(mont.to_mont(z), q);
    int m = s;
    while (true) {
      U64 b = c;
      for (int j = 0; j < m - i - 1; ++j) {
        b = mont.mul(b, b);
      }
      m = i;
      c = mont.mul(b, b);
      x = mont.mul(x, b);
      t = mont.mul(t, c);
      if (t == one) break;
      i = 0;
      tt = t;
      while (tt != one) {
        tt = mont.mul(tt, tt);
        ++i;
      }
    }
  }

  long long res = (long long)mont.from_mont(x);
  return res <= p - res ? res : p - res;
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
  std::vector<std::optional<long long>> res(q);
  for (int i = 0; i < q; ++i) {
    res[i] = sqrt_mod_tonelli(qs[i].first, qs[i].second);
  }
  double run_sec = timer.elapsed();

  unsigned long long ans_hash = 0;
  for (int i = 0; i < q; ++i) {
    unsigned long long v =
        res[i].has_value() ? (unsigned long long)(*res[i]) : ~0ULL;
    ans_hash = library3372::internal::hash_combine(ans_hash, v);
  }

  std::cout << "hash " << ans_hash << '\n';
  std::cout << "time total " << run_sec << '\n';
  return 0;
}
