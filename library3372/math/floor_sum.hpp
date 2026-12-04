// Repository: Library3372
// File: library3372/math/floor_sum.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/math/floor_sum.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_MATH_FLOOR_SUM_HPP_
#define LIBRARY3372_LIBRARY3372_MATH_FLOOR_SUM_HPP_

#include <cassert>
#include <utility>

namespace library3372 {
namespace internal_floor_sum {

using U32 = unsigned int;
using I64 = long long;
using U64 = unsigned long long;

constexpr U64 tri(U64 n) { return (n >> 1) * ((n - 1ULL) | (n & 1ULL)); }

constexpr void normalize_neg(I64& x, I64 m, U64 weight, U64& ans) {
  I64 q = x / m;
  I64 r = x % m;
  if (r < 0) {
    r += m;
    --q;
  }
  ans += weight * (U64)q;
  x = r;
}

template <typename U>
constexpr void step_reduce(U64& ans, U n, U& m, U& a, U& b) {
  std::swap(m, a);
  if ((a >> 1) < m) {
    ans += tri(n);
    a -= m;
    if (b >= m) {
      ans += n;
      b -= m;
    }
  } else {
    ans += tri(n) * (a / m);
    a %= m;
    if (b >= m) {
      ans += (U64)n * (b / m);
      b %= m;
    }
  }
}

constexpr U64 floor_sum_u32(U64 ans, U32 n, U32 m, U32 a, U32 b) {
  while (true) {
    const U64 y_max = (U64)a * n + b;
    if (y_max < m) return ans;
    n = (U32)(y_max / m);
    b = (U32)(y_max % m);
    step_reduce(ans, n, m, a, b);
  }
}

constexpr I64 floor_sum(I64 n, I64 m, I64 a, I64 b) {
  assert(n >= 0);
  assert(m >= 1);
  if (n == 0) return 0;

  U64 un = (U64)n;
  U64 um = (U64)m;
  U64 ans = 0;

  if (a < 0) normalize_neg(a, m, tri(un), ans);
  if (b < 0) normalize_neg(b, m, un, ans);

  U64 ua = (U64)a;
  U64 ub = (U64)b;

  if (ua >= um) {
    ans += tri(un) * (ua / um);
    ua %= um;
  }
  if (ub >= um) {
    ans += un * (ub / um);
    ub %= um;
  }

  while (true) {
    if ((un | um) <= 0xffffffffULL) {
      return (I64)floor_sum_u32(ans, (U32)un, (U32)um, (U32)ua, (U32)ub);
    }
    const unsigned __int128 y_max = (unsigned __int128)ua * un + ub;
    if (y_max < um) break;
    if ((y_max >> 64) == 0) {
      const U64 y64 = (U64)y_max;
      un = y64 / um;
      ub = y64 % um;
    } else {
      un = (U64)(y_max / um);
      ub = (U64)(y_max % um);
    }
    step_reduce(ans, un, um, ua, ub);
  }
  return (I64)ans;
}

}  // namespace internal_floor_sum

// Sum of floor of linear function via Euclidean lattice-point reduction
// https://atcoder.github.io/ac-library/production/document_en/math.html
constexpr long long floor_sum(long long n, long long m, long long a,
                              long long b) {
  return internal_floor_sum::floor_sum(n, m, a, b);
}

}  // namespace library3372

#endif  // LIBRARY3372_LIBRARY3372_MATH_FLOOR_SUM_HPP_
