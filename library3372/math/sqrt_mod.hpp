// Repository: Library3372
// File: library3372/math/sqrt_mod.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/math/sqrt_mod.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_MATH_SQRT_MOD_HPP_
#define LIBRARY3372_LIBRARY3372_MATH_SQRT_MOD_HPP_

#include <bit>
#include <cassert>
#include <optional>

#include "library3372/internal/debug/debug.hpp"
#include "library3372/internal/math/montgomery.hpp"
#ifdef LIBRARY3372_INTERNAL_DEBUG
#include "library3372/math/is_prime.hpp"
#endif

namespace library3372 {
namespace internal_sqrt_mod {

using U64 = unsigned long long;
using I64 = long long;

constexpr int jacobi_bin(U64 a, U64 n) {
  int neg = 0;
  while (a != 0) {
    const int s = std::countr_zero(a);
    a >>= s;
    neg ^= (s & 1) & (int)((n ^ (n >> 1)) >> 1);
    if (a < n) {
      neg ^= (int)((a & n) >> 1) & 1;
      const U64 tmp = a;
      a = n - a;
      n = tmp;
    } else {
      a -= n;
    }
  }
  return n == 1 ? (neg != 0 ? -1 : 1) : 0;
}

constexpr std::optional<I64> sqrt_mod(I64 a, I64 p) {
  assert(p == 2 || (p >= 3 && (p & 1) == 1));
#ifdef LIBRARY3372_INTERNAL_DEBUG
  assert(is_prime(p));
#endif
  I64 rem = a % p;
  if (rem < 0) rem += p;
  if (rem <= 1) return rem;

  const U64 u = (U64)p;
  const internal::Montgomery64 mont(u);
  const U64 one = mont.one();
  const U64 am = mont.to_mont((U64)rem);

  const int s = std::countr_zero(u - 1ULL);
  if (s == 1) {
    const U64 xm = mont.pow(am, (u + 1ULL) >> 2);
    if (mont.mul(xm, xm) != am) return std::nullopt;
    const I64 res = (I64)mont.from_mont(xm);
    return res <= p - res ? res : p - res;
  }

  // Atkin's formula for p == 5 (mod 8)
  if (s == 2) {
    const U64 two_a = mont.add(am, am);
    const U64 v = mont.pow(two_a, (u - 5ULL) >> 3);
    const U64 im = mont.mul(two_a, mont.mul(v, v));
    const U64 xm = mont.mul(mont.mul(am, v), mont.sub(im, one));
    if (mont.mul(xm, xm) != am) return std::nullopt;
    const I64 res = (I64)mont.from_mont(xm);
    return res <= p - res ? res : p - res;
  }

  const U64 q = (u - 1ULL) >> s;
  const U64 r = mont.pow(am, (q - 1ULL) >> 1);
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

    if (i * i >= 8 * std::bit_width(u)) {
      const U64 ur = (U64)rem;
      U64 t_int = 1ULL;
      U64 w_int = 0;
      while (true) {
        const U64 t2 = (U64)(((unsigned __int128)t_int * t_int) % u);
        w_int = t2 >= ur ? t2 - ur : u - ur + t2;
        if (jacobi_bin(w_int, u) == -1) break;
        ++t_int;
      }

      const U64 tm = mont.to_mont(t_int);
      const U64 wm = mont.to_mont(w_int);
      const U64 e = (u + 1ULL) >> 1;
      U64 rx = tm;
      U64 ry = one;
      for (U64 bit = 1ULL << (std::bit_width(e) - 2); bit > 0; bit >>= 1) {
        const U64 xx = mont.mul(rx, rx);
        const U64 yy = mont.mul(ry, ry);
        const U64 xy = mont.mul(rx, ry);
        rx = mont.add(xx, mont.mul(yy, wm));
        ry = mont.add(xy, xy);
        if ((e & bit) != 0ULL) {
          const U64 nx = mont.add(mont.mul(rx, tm), mont.mul(ry, wm));
          ry = mont.add(rx, mont.mul(ry, tm));
          rx = nx;
        }
      }

      const I64 res = (I64)mont.from_mont(rx);
      return res <= p - res ? res : p - res;
    }

    U64 z = 3;
    while (jacobi_bin(z, u) != -1) {
      ++z;
    }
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

  const I64 res = (I64)mont.from_mont(x);
  return res <= p - res ? res : p - res;
}

}  // namespace internal_sqrt_mod

// Hybrid Tonelli-Shanks / Atkin / Cipolla modular square root
// https://en.wikipedia.org/wiki/Tonelli%E2%80%93Shanks_algorithm
// https://en.wikipedia.org/wiki/Cipolla%27s_algorithm
constexpr std::optional<long long> sqrt_mod(long long a, long long p) {
  return internal_sqrt_mod::sqrt_mod(a, p);
}

}  // namespace library3372

#endif  // LIBRARY3372_LIBRARY3372_MATH_SQRT_MOD_HPP_
