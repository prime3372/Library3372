// Repository: Library3372
// File: library3372/math/kth_root.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/math/kth_root.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_MATH_KTH_ROOT_HPP_
#define LIBRARY3372_LIBRARY3372_MATH_KTH_ROOT_HPP_

#include <bit>
#include <cassert>
#include <cmath>
#include <concepts>
#include <type_traits>

#include "library3372/internal/type_traits/is_integer.hpp"
#include "library3372/math/isqrt.hpp"

namespace library3372 {
namespace internal_kth_root {

using U32 = unsigned int;
using U64 = unsigned long long;
using U128 = unsigned __int128;

template <typename U> constexpr int bit_width_u(U u) {
  if constexpr (sizeof(U) <= sizeof(U64)) {
    return std::bit_width(u);
  } else {
    const U64 hi = (U64)(u >> 64);
    return hi != 0ULL ? 64 + std::bit_width(hi) : std::bit_width((U64)u);
  }
}

template <typename U> constexpr bool mul_le(U a, U b, U u, U& out) {
  if constexpr (sizeof(U) <= sizeof(U32)) {
    const U64 p = (U64)a * b;
    if (p > u) return false;
    out = (U)p;
    return true;
  } else if constexpr (sizeof(U) <= sizeof(U64)) {
    const U128 p = (U128)a * b;
    if (p > u) return false;
    out = (U)p;
    return true;
  } else {
    return !__builtin_mul_overflow(a, b, &out) && out <= u;
  }
}

template <typename U> constexpr bool pow_le(U x, U32 k, U u) {
  U res = 1;
  while (true) {
    if ((k & 1U) != 0U && !mul_le(res, x, u, res)) return false;
    k >>= 1;
    if (k == 0) return true;
    if (!mul_le(x, x, u, x)) return false;
  }
}

template <typename U> constexpr bool cube_le(U64 s, U u) {
  if constexpr (sizeof(U) <= sizeof(U32)) {
    return (U64)s * s * s <= u;
  } else if constexpr (sizeof(U) <= sizeof(U64)) {
    return (U128)s * s * s <= u;
  } else {
    const U128 sq = (U128)s * s;
    U128 cube = 0;
    return !__builtin_mul_overflow(sq, (U128)s, &cube) && cube <= u;
  }
}

template <typename U, typename K> constexpr U64 kth_root_u(U u, K k) {
  const int w = bit_width_u(u);
  using UK = std::conditional_t<(sizeof(K) > sizeof(U64)), U128, U64>;
  if ((UK)k >= (UK)w) return 1;
  const U32 uk = (U32)k;
  const int b = (w - 1) / (int)uk;
  const U64 lo_bound = 1ULL << b;
  const U64 hi_bound = lo_bound << 1;

  if (std::is_constant_evaluated() || b <= 3) {
    U64 lo = lo_bound;
    U64 hi = hi_bound;
    while (hi - lo > 1) {
      const U64 mid = (lo + hi) >> 1;
      if (pow_le((U)mid, uk, u)) {
        lo = mid;
      } else {
        hi = mid;
      }
    }
    return lo;
  }

  auto clamp_guess = [&](U64 s) -> U64 {
    if (s < lo_bound) return lo_bound;
    if (s >= hi_bound) return hi_bound - 1;
    return s;
  };

  if (uk == 3) {
    U64 s = clamp_guess((U64)std::cbrt((double)u));
    if (!cube_le(s, u)) {
      do {
        --s;
      } while (!cube_le(s, u));
    } else {
      while (cube_le(s + 1, u)) ++s;
    }
    return s;
  }

  U64 s = clamp_guess((U64)std::exp2(std::log2((double)u) / (double)uk));
  if (!pow_le((U)s, uk, u)) {
    do {
      --s;
    } while (!pow_le((U)s, uk, u));
  } else {
    while (pow_le((U)(s + 1), uk, u)) ++s;
  }
  return s;
}

}  // namespace internal_kth_root

// Integer k-th root via floating-point approximation + adjustment / binary search
// https://en.wikipedia.org/wiki/Nth_root
template <typename T, typename K>
  requires(internal::is_integer_v<T> && internal::is_integer_v<K>)
constexpr T kth_root(T n, K k) {
  if constexpr (internal::is_signed_integer_v<T>) assert(n >= 0);
  if constexpr (std::same_as<std::remove_cv_t<K>, bool>) {
    assert(k);
    return n;
  } else {
    assert(k >= (K)1);
    if constexpr (std::same_as<std::remove_cv_t<T>, bool>) {
      return n;
    } else {
      if (n <= 1 || k == (K)1) return n;
      if (k == (K)2) return isqrt(n);
      if (k == (K)4) return isqrt(isqrt(n));
      if constexpr (sizeof(T) <= sizeof(unsigned int)) {
        return (T)internal_kth_root::kth_root_u((unsigned int)n, k);
      } else if constexpr (sizeof(T) <= sizeof(unsigned long long)) {
        return (T)internal_kth_root::kth_root_u((unsigned long long)n, k);
      } else {
        return (T)internal_kth_root::kth_root_u((unsigned __int128)n, k);
      }
    }
  }
}

}  // namespace library3372

#endif  // LIBRARY3372_LIBRARY3372_MATH_KTH_ROOT_HPP_
