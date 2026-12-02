// Repository: Library3372
// File: library3372/math/factorize.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/math/factorize.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_MATH_FACTORIZE_HPP_
#define LIBRARY3372_LIBRARY3372_MATH_FACTORIZE_HPP_

#include <algorithm>
#include <bit>
#include <cassert>
#include <numeric>
#include <type_traits>
#include <utility>
#include <vector>

#include "library3372/internal/math/montgomery.hpp"
#include "library3372/internal/random/xorshift.hpp"
#include "library3372/math/is_prime.hpp"

namespace library3372 {
namespace internal_factorize {

using U64 = unsigned long long;
using I64 = long long;

inline U64 next_random_u64() {
  thread_local internal::Xorshift64 rng;
  return rng();
}

// Multi-walk Brent's cycle detection variant of Pollard's rho algorithm
// https://en.wikipedia.org/wiki/Pollard%27s_rho_algorithm
template <bool Lazy, int Walks, int Lim>
constexpr U64 pollard_rho_impl(U64 n, U64 c_init, U64 y_init) {
  static_assert(Walks == 1 || Walks == 2);
  const internal::Montgomery64 mont(n);
  const U64 mod2 = n * 2ULL;
  U64 c0 = c_init;
  U64 c1 = (Walks == 2) ? mont.add(c0, mont.one()) : 0ULL;

  auto advance = [&](U64& y, U64 c) {
    if constexpr (Lazy) {
      y = mont.mul_2m(y, y) + c;
      if (y >= mod2) y -= mod2;
    } else {
      y = mont.add(mont.mul(y, y), c);
    }
  };

  for (;;) {
    U64 y0 = y_init;
    U64 y1 = (Walks == 2) ? mont.add(y0, mont.one()) : 0ULL;
    U64 q = mont.one();
    U64 g = 1;
    U64 r = 1;
    while (g == 1) {
      const U64 x0 = y0;
      const U64 x1 = y1;
      U64 k = 0;
      while (k < r && g == 1) {
        const U64 ys0 = y0;
        const U64 ys1 = y1;
        const U64 lim = (r - k < (U64)Lim ? r - k : (U64)Lim);
        for (U64 i = 0; i < lim; ++i) {
          advance(y0, c0);
          const U64 d0 = x0 > y0 ? x0 - y0 : y0 - x0;
          if constexpr (Walks == 2) {
            advance(y1, c1);
            const U64 d1 = x1 > y1 ? x1 - y1 : y1 - x1;
            if constexpr (Lazy) {
              q = mont.mul_2m(q, mont.mul_2m(d0, d1));
            } else {
              q = mont.mul(q, mont.mul(d0, d1));
            }
          } else {
            if constexpr (Lazy) {
              q = mont.mul_2m(q, d0);
            } else {
              q = mont.mul(q, d0);
            }
          }
        }
        g = std::gcd(q, n);
        k += lim;
        if (g == n) {
          y0 = ys0;
          y1 = ys1;
          for (U64 i = 0; i < lim; ++i) {
            advance(y0, c0);
            const U64 d0 = x0 > y0 ? x0 - y0 : y0 - x0;
            g = std::gcd(d0, n);
            if (g != 1) {
              if (g < n) return g;
              break;
            }
            if constexpr (Walks == 2) {
              advance(y1, c1);
              const U64 d1 = x1 > y1 ? x1 - y1 : y1 - x1;
              g = std::gcd(d1, n);
              if (g != 1) {
                if (g < n) return g;
                break;
              }
            }
          }
          break;
        }
      }
      r <<= 1;
    }
    if (g > 1 && g < n) return g;
    if constexpr (Walks == 2) {
      c0 = mont.add(c1, mont.one());
      c1 = mont.add(c0, mont.one());
    } else {
      c0 = mont.add(c0, mont.one());
    }
  }
}

constexpr U64 pollard_rho(U64 n) {
  if ((n & 1ULL) == 0) return 2;
  U64 c_init = 1;
  U64 y_init = 2;
  if (!std::is_constant_evaluated() && n >= (1ULL << 32)) {
    c_init = next_random_u64() % (n - 1) + 1;
    y_init = next_random_u64() % (n - 1) + 1;
  }
  if (n < (1ULL << 32)) {
    return pollard_rho_impl<true, 1, 64>(n, c_init, y_init);
  }
  if (n < (1ULL << 62)) {
    return pollard_rho_impl<true, 2, 512>(n, c_init, y_init);
  }
  return pollard_rho_impl<false, 2, 512>(n, c_init, y_init);
}

constexpr void factor_odd(U64 n, bool known_composite, U64* factors, int& cnt) {
  if (n <= 1) return;
  if (!known_composite && (n < 9ULL || is_prime((I64)n))) {
    factors[cnt++] = n;
    return;
  }
  U64 d = pollard_rho(n);
  factor_odd(d, false, factors, cnt);
  factor_odd(n / d, false, factors, cnt);
}

constexpr std::vector<std::pair<I64, int>> factorize(I64 n) {
  assert(n >= 1);
  if (n == 1) return {};

  std::vector<std::pair<I64, int>> res;
  U64 u = (U64)n;
  int tz = std::countr_zero(u);
  if (tz > 0) {
    res.emplace_back(2LL, tz);
    u >>= tz;
  }
  if (u == 1) return res;

  if (u < (1ULL << 15)) {
    for (U64 d = 3; d * d <= u; d += 2) {
      if (u % d == 0) {
        int e = 0;
        do {
          u /= d;
          ++e;
        } while (u % d == 0);
        res.emplace_back((I64)d, e);
      }
    }
    if (u > 1) res.emplace_back((I64)u, 1);
    return res;
  }

  if (is_prime((I64)u)) {
    res.emplace_back((I64)u, 1);
    return res;
  }

  U64 factors[64] = {};
  int cnt = 0;
  factor_odd(u, true, factors, cnt);
  std::sort(factors, factors + cnt);
  for (int i = 0; i < cnt;) {
    int j = i + 1;
    while (j < cnt && factors[j] == factors[i]) {
      ++j;
    }
    res.emplace_back((I64)factors[i], j - i);
    i = j;
  }
  return res;
}

}  // namespace internal_factorize

// Prime factorization via Pollard's rho algorithm
// https://en.wikipedia.org/wiki/Pollard%27s_rho_algorithm
constexpr std::vector<std::pair<long long, int>> factorize(long long n) {
  return internal_factorize::factorize(n);
}

}  // namespace library3372

#endif  // LIBRARY3372_LIBRARY3372_MATH_FACTORIZE_HPP_
